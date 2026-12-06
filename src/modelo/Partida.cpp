#include "Partida.h"

#include "Alvo.h"
#include "Carta.h"
#include "Criatura.h"
#include "JogadorHumano.h"
#include "JogadorIA.h"
#include "Tesouro.h"
#include "persistencia/Catalogo.h"

// ------------------- CONSTANTES --- //

const char* const NOME_HUMANO = "Você";
const char* const NOME_IA = "IA";

// ------------------- CICLO DE VIDA --- //

Partida::Partida(Catalogo& catalogo, const std::string& personagem)
    : humano(nullptr),
      ia(nullptr),
      daVez(INDICE_HUMANO),
      turno(0),
      resultado(ResultadoPartida::EmAndamento),
      log(),
      gerador(),
      catalogo(catalogo),
      eventos()
{
    criarJogadores(personagem);
}

Partida::Partida(Catalogo& catalogo, const std::string& personagem, int semente)
    : humano(nullptr),
      ia(nullptr),
      daVez(INDICE_HUMANO),
      turno(0),
      resultado(ResultadoPartida::EmAndamento),
      log(),
      gerador(semente),
      catalogo(catalogo),
      eventos()
{
    criarJogadores(personagem);
}

/* A Partida e dona dos dois jogadores; cada jogador libera as proprias cartas */
Partida::~Partida()
{
    delete humano;
    delete ia;
}

// ------------------- PREPARACAO --- //

void Partida::iniciar()
{
    humano->getDeck().embaralhar(gerador);
    ia->getDeck().embaralhar(gerador);
    for (int i = 0; i < CARTAS_INICIAIS; i++) {
        humano->comprarCarta(gerador);
        ia->comprarCarta(gerador);
    }

    daVez = gerador.inteiro(INDICE_HUMANO, INDICE_IA);
    int bonus = gerador.inteiro(BONUS_SEGUNDO_MINIMO, BONUS_SEGUNDO_MAXIMO);
    Jogador& segundo = adversarioDe(jogadorDaVez());
    segundo.getTesouro().receber(bonus);

    log.registrar(humano->getHeroi().getPersonagem() + " x " + ia->getHeroi().getPersonagem());
    log.registrar(jogadorDaVez().getNome() + " começa; " + segundo.getNome() + " recebe "
                  + textoDracmas(bonus) + " por jogar em segundo");

    ia->fazerMulligan(*this);
}

/* Compra a substituta antes de devolver a antiga: a mesma carta nao volta na troca */
void Partida::trocarCartasMulligan(Jogador& jogador, int indice)
{
    if (turno != 0 || jogador.getDeck().estaVazia() || jogador.getMao().cartaEm(indice) == nullptr) {
        return;
    }
    Carta* nova = jogador.getDeck().retirarTopo();
    Carta* antiga = jogador.getMao().substituir(indice, nova);
    jogador.getDeck().adicionar(antiga);
    jogador.getDeck().embaralhar(gerador);
    log.registrar(jogador.getNome() + " troca uma carta da mão inicial");
}

// ------------------- TURNO --- //

void Partida::iniciarTurno()
{
    if (terminou()) {
        return;
    }
    turno++;
    Jogador& jogador = jogadorDaVez();
    jogador.getTesouro().iniciarTurno();
    jogador.getHeroi().novoTurno();
    jogador.getMesa().novoTurno();
    log.registrar("--- Turno " + std::to_string(turno) + ": " + jogador.getNome() + " ("
                  + textoDracmas(jogador.getTesouro().getEstoque()) + ") ---");
    comprarCarta(jogador);
}

void Partida::encerrarTurno()
{
    if (terminou()) {
        return;
    }
    log.registrar(jogadorDaVez().getNome() + " encerra o turno");
    daVez = (daVez == INDICE_HUMANO) ? INDICE_IA : INDICE_HUMANO;
    iniciarTurno();
}

void Partida::desistir()
{
    if (terminou()) {
        return;
    }
    resultado = ResultadoPartida::Derrota;
    log.registrar(humano->getNome() + " desiste. Derrota!");
}

// ------------------- ACOES DE QUEM ESTA NA VEZ --- //

/* Tudo e conferido antes de cobrar: se recusar, nada muda */
bool Partida::jogarCarta(int indiceMao, const Alvo& alvo)
{
    if (!podeJogarCarta(indiceMao, alvo)) {
        return false;
    }
    Jogador& jogador = jogadorDaVez();
    Carta* carta = jogador.getMao().cartaEm(indiceMao);

    jogador.getTesouro().pagar(carta->getCusto());
    jogador.getMao().remover(indiceMao);
    jogador.registrarCartaJogada();
    log.registrar(jogador.getNome() + " joga " + carta->getNome());

    carta->jogar(*this, jogador, alvo);

    resolverMortes();
    verificarFim();
    return true;
}

bool Partida::atacar(int atacante, int defensor)
{
    if (!podeAtacar(atacante, defensor)) {
        return false;
    }
    Jogador& jogador = jogadorDaVez();
    Jogador& adversario = adversarioDe(jogador);
    Criatura* criaturaAtacante = jogador.getMesa().criaturaEm(atacante);
    Criatura* criaturaDefensora = adversario.getMesa().criaturaEm(defensor);

    // Criatura::atacar aplica os dois danos por dentro (RN23): os eventos saem do
    // estado lido antes, primeiro o do defensor, depois o do contra-ataque
    Alvo alvoDefensor(*criaturaDefensora);
    Alvo alvoAtacante(*criaturaAtacante);
    int vidaDefensor = alvoDefensor.vidaAtual();
    bool defensorProtegido = alvoDefensor.estaProtegido();
    int vidaAtacante = alvoAtacante.vidaAtual();
    bool atacanteProtegido = alvoAtacante.estaProtegido();

    // Cada lado soma o dano efetivo que causou: o atacante no ataque, o defensor no contra-ataque
    int danoSofrido = 0;
    int danoCausado = criaturaAtacante->atacar(*criaturaDefensora, danoSofrido);
    registrarDano(alvoDefensor, vidaDefensor, 0, defensorProtegido);
    registrarDano(alvoAtacante, vidaAtacante, 0, atacanteProtegido);
    jogador.registrarDanoCausado(danoCausado);
    adversario.registrarDanoCausado(danoSofrido);
    log.registrar(nomeComDono(*criaturaAtacante, jogador) + " ataca " + nomeComDono(*criaturaDefensora, adversario));

    resolverMortes();
    verificarFim();
    return true;
}

bool Partida::atacar(int atacante)
{
    if (!podeAtacar(atacante)) {
        return false;
    }
    Jogador& jogador = jogadorDaVez();
    Jogador& adversario = adversarioDe(jogador);
    Criatura* criaturaAtacante = jogador.getMesa().criaturaEm(atacante);
    Alvo alvoHeroi(adversario.getHeroi());
    int vidaAntes = alvoHeroi.vidaAtual();
    int escudoAntes = alvoHeroi.escudoAtual();

    jogador.registrarDanoCausado(criaturaAtacante->atacar(adversario.getHeroi()));
    registrarDano(alvoHeroi, vidaAntes, escudoAntes, false);
    log.registrar(nomeComDono(*criaturaAtacante, jogador) + " ataca " + adversario.getHeroi().getPersonagem()
                  + " (" + std::to_string(criaturaAtacante->getAtaque()) + " de dano)");

    verificarFim();
    return true;
}

bool Partida::usarPoder(const Alvo& alvo)
{
    if (!podeUsarPoder(alvo)) {
        return false;
    }
    Jogador& jogador = jogadorDaVez();
    Heroi& heroi = jogador.getHeroi();

    jogador.getTesouro().pagar(heroi.getCustoPoder());
    heroi.marcarPoderUsado();
    causarDano(jogador, alvo, heroi.getDanoPoder());
    log.registrar(heroi.getPersonagem() + " usa o poder em " + alvo.descricao() + " ("
                  + std::to_string(heroi.getDanoPoder()) + " de dano)");

    resolverMortes();
    verificarFim();
    return true;
}

/* A carta comprada pela IA nao e revelada no log (RN33 vale para os dois lados) */
void Partida::comprarCarta(Jogador& jogador)
{
    int maoAntes = jogador.getMao().quantidade();
    bool haviaCartas = !jogador.getDeck().estaVazia() || !jogador.getDescarte().estaVazia();
    if (jogador.precisaRefazerDeck()) {
        log.registrar(jogador.getNome() + " embaralha o descarte, que vira o novo deck");
    }

    jogador.comprarCarta(gerador);

    if (jogador.getMao().quantidade() > maoAntes) {
        if (jogador.controladoPorIA()) {
            log.registrar(jogador.getNome() + " compra uma carta");
        } else {
            Carta* comprada = jogador.getMao().cartaEm(jogador.getMao().quantidade() - 1);
            log.registrar(jogador.getNome() + " compra " + comprada->getNome());
        }
    } else if (haviaCartas) {
        Carta* perdida = jogador.getDescarte().cartaEm(jogador.getDescarte().quantidade() - 1);
        log.registrar("Mão cheia: " + perdida->getNome() + " vai para o descarte");
    } else {
        log.registrar(jogador.getNome() + " não tem cartas para comprar");
    }
}

/* Polimorfismo: a Partida nao sabe que quem esta na vez e um JogadorIA e nao usa
   dynamic_cast; so pede a proxima acao pela referencia de Jogador (o humano devolve false) */
bool Partida::executarAcaoAutomatica()
{
    if (terminou()) {
        return false;
    }
    return jogadorDaVez().executarProximaAcao(*this);
}

// ------------------- MUDANCAS DE VIDA, ESCUDO E BONUS --- //

/* O estado e lido antes de aplicar: o evento diz o que mudou de fato.
   A estatistica soma so o dano efetivo no heroi e nas criaturas do adversario */
int Partida::causarDano(Jogador& autor, const Alvo& alvo, int dano)
{
    bool noAdversario = pertenceA(alvo, adversarioDe(autor));
    int vidaAntes = alvo.vidaAtual();
    int escudoAntes = alvo.escudoAtual();
    bool protegidoAntes = alvo.estaProtegido();

    int efetivo = alvo.receberDano(dano);
    registrarDano(alvo, vidaAntes, escudoAntes, protegidoAntes);
    if (noAdversario) {
        autor.registrarDanoCausado(efetivo);
    }
    return efetivo;
}

/* Cura que nao recupera nada (vida cheia) nao gera evento */
int Partida::curar(const Alvo& alvo, int quantidade)
{
    int vidaAntes = alvo.vidaAtual();
    alvo.curar(quantidade);
    int recuperado = alvo.vidaAtual() - vidaAntes;
    if (recuperado > 0) {
        eventos.push_back(EventoBatalha(alvo, TipoEventoBatalha::Cura, recuperado));
    }
    return recuperado;
}

void Partida::aplicarBuff(Criatura& criatura, const Atributos& bonus)
{
    criatura.aplicarBuff(bonus);
    eventos.push_back(EventoBatalha(Alvo(criatura), bonus));
}

std::vector<EventoBatalha> Partida::consumirEventos()
{
    std::vector<EventoBatalha> consumidos = eventos;
    eventos.clear();
    return consumidos;
}

// ------------------- CONSULTA DAS ACOES (SEM ALTERAR NADA) --- //

/* Custo, depois as regras do tipo de carta (mesa cheia, alvo obrigatorio...) */
bool Partida::podeJogarCarta(int indiceMao, const Alvo& alvo) const
{
    if (terminou()) {
        return false;
    }
    const Jogador& jogador = jogadorDaVez();
    const Carta* carta = jogador.getMao().cartaEm(indiceMao);
    if (carta == nullptr || carta->getCusto() > jogador.getTesouro().getEstoque()) {
        return false;
    }
    return carta->podeSerJogada(*this, jogador, alvo);
}

/* Com Provocar na mesa inimiga, so uma criatura com Provocar pode ser atacada (RN22) */
bool Partida::podeAtacar(int atacante, int defensor) const
{
    if (terminou()) {
        return false;
    }
    const Jogador& jogador = jogadorDaVez();
    const Jogador& adversario = adversarioDe(jogador);
    const Criatura* criaturaAtacante = jogador.getMesa().criaturaEm(atacante);
    const Criatura* criaturaDefensora = adversario.getMesa().criaturaEm(defensor);
    if (criaturaAtacante == nullptr || criaturaDefensora == nullptr || !criaturaAtacante->podeAtacar()) {
        return false;
    }
    return !adversario.getMesa().temProvocar() || criaturaDefensora->temProvocar();
}

/* Ao heroi: so se nao houver Provocar na mesa inimiga */
bool Partida::podeAtacar(int atacante) const
{
    if (terminou()) {
        return false;
    }
    const Jogador& jogador = jogadorDaVez();
    const Criatura* criaturaAtacante = jogador.getMesa().criaturaEm(atacante);
    if (criaturaAtacante == nullptr || !criaturaAtacante->podeAtacar()) {
        return false;
    }
    return !adversarioDe(jogador).getMesa().temProvocar();
}

/* O poder nao e um ataque de criatura: ignora Provocar, como no Hearthstone */
bool Partida::podeUsarPoder(const Alvo& alvo) const
{
    if (terminou()) {
        return false;
    }
    const Jogador& jogador = jogadorDaVez();
    return jogador.getHeroi().podeUsarPoder(jogador.getTesouro().getEstoque()) && alvoEstaEmJogo(alvo);
}

// ------------------- CONSULTA --- //

Jogador& Partida::getHumano()
{
    return *humano;
}

const Jogador& Partida::getHumano() const
{
    return *humano;
}

Jogador& Partida::getIA()
{
    return *ia;
}

const Jogador& Partida::getIA() const
{
    return *ia;
}

Jogador& Partida::jogadorDaVez()
{
    return (daVez == INDICE_HUMANO) ? *humano : *ia;
}

const Jogador& Partida::jogadorDaVez() const
{
    return (daVez == INDICE_HUMANO) ? *humano : *ia;
}

Jogador& Partida::adversarioDe(const Jogador& jogador)
{
    return (&jogador == humano) ? *ia : *humano;
}

const Jogador& Partida::adversarioDe(const Jogador& jogador) const
{
    return (&jogador == humano) ? *ia : *humano;
}

bool Partida::alvoEstaEmJogo(const Alvo& alvo) const
{
    if (alvo.ehHeroi()) {
        return alvo.getHeroi() == &humano->getHeroi() || alvo.getHeroi() == &ia->getHeroi();
    }
    if (alvo.ehCriatura()) {
        return humano->getMesa().contem(alvo.getCriatura()) || ia->getMesa().contem(alvo.getCriatura());
    }
    return false;
}

bool Partida::ehVezDoHumano() const
{
    return daVez == INDICE_HUMANO;
}

bool Partida::terminou() const
{
    return resultado != ResultadoPartida::EmAndamento;
}

int Partida::getTurno() const
{
    return turno;
}

ResultadoPartida Partida::getResultado() const
{
    return resultado;
}

int Partida::getSemente() const
{
    return gerador.getSemente();
}

LogPartida& Partida::getLog()
{
    return log;
}

const LogPartida& Partida::getLog() const
{
    return log;
}

// ------------------- AUXILIARES --- //

void Partida::criarJogadores(const std::string& personagem)
{
    Heroi heroiHumano = catalogo.heroiPorNome(personagem);
    Heroi heroiIA = catalogo.heroiAleatorio(gerador);
    humano = new JogadorHumano(NOME_HUMANO, heroiHumano);
    ia = new JogadorIA(NOME_IA, heroiIA);
    catalogo.montarDeck(*humano, heroiHumano.getClasse());
    catalogo.montarDeck(*ia, heroiIA.getClasse());
}

/* Repete enquanto houver mortes: um "Ao morrer" pode causar outras */
void Partida::resolverMortes()
{
    // Quem esta na vez resolve primeiro: isso decide a morte simultanea dos herois
    bool houveMorte = true;
    while (houveMorte && !terminou()) {
        bool morreuDaVez = resolverMortesDe(jogadorDaVez());
        bool morreuAdversario = !terminou() && resolverMortesDe(adversarioDe(jogadorDaVez()));
        houveMorte = morreuDaVez || morreuAdversario;
    }
}

/* A criatura morta vai para o descarte ja reiniciada; so entao o "Ao morrer" dispara */
bool Partida::resolverMortesDe(Jogador& jogador)
{
    // Ao sair da mesa ela tambem leva embora os modificadores de renda que gerava
    bool algumaMorreu = false;
    Mesa& mesa = jogador.getMesa();
    for (int i = mesa.quantidade() - 1; i >= 0; i--) {
        Criatura* criatura = mesa.criaturaEm(i);
        if (criatura == nullptr || criatura->estaViva()) {
            continue;
        }
        mesa.remover(i);
        humano->getTesouro().removerModificadoresDe(criatura);
        ia->getTesouro().removerModificadoresDe(criatura);
        criatura->reiniciar();
        jogador.getDescarte().adicionar(criatura);
        algumaMorreu = true;
        log.registrar(nomeComDono(*criatura, jogador) + " morre");

        const std::vector<Efeito>& efeitos = criatura->getEfeitos();
        for (int j = 0; j < static_cast<int>(efeitos.size()); j++) {
            if (efeitos[j].getGatilho() == Gatilho::AoMorrer) {
                efeitos[j].aplicar(*this, jogador, Alvo());
            }
        }
        verificarFim();
        if (terminou()) {
            return true;
        }
    }
    return algumaMorreu;
}

/* Nome da criatura seguido do dono, para o log dizer de que lado ela e: "Hoplita Estagiario (IA)" */
std::string Partida::nomeComDono(const Criatura& criatura, const Jogador& dono) const
{
    return criatura.getNome() + " (" + dono.getNome() + ")";
}

/* A Protecao absorve o golpe inteiro: so esse evento, sem "-0" */
void Partida::registrarDano(const Alvo& alvo, int vidaAntes, int escudoAntes, bool protegidoAntes)
{
    if (protegidoAntes && !alvo.estaProtegido()) {
        eventos.push_back(EventoBatalha(alvo, TipoEventoBatalha::ProtecaoPerdida, 0));
    }
    int escudoPerdido = escudoAntes - alvo.escudoAtual();
    if (escudoPerdido > 0) {
        eventos.push_back(EventoBatalha(alvo, TipoEventoBatalha::DanoEscudo, escudoPerdido));
    }
    int vidaPerdida = vidaAntes - alvo.vidaAtual();
    if (vidaPerdida > 0) {
        eventos.push_back(EventoBatalha(alvo, TipoEventoBatalha::DanoVida, vidaPerdida));
    }
}

bool Partida::pertenceA(const Alvo& alvo, const Jogador& jogador) const
{
    if (alvo.ehHeroi()) {
        return alvo.getHeroi() == &jogador.getHeroi();
    }
    if (alvo.ehCriatura()) {
        return jogador.getMesa().contem(alvo.getCriatura());
    }
    return false;
}

/* Morte dos dois herois ao mesmo tempo: vence quem esta na vez */
void Partida::verificarFim()
{
    if (terminou()) {
        return;
    }
    bool humanoPerdeu = humano->estaDerrotado();
    bool iaPerdeu = ia->estaDerrotado();
    if (!humanoPerdeu && !iaPerdeu) {
        return;
    }
    if (humanoPerdeu && iaPerdeu) {
        resultado = ehVezDoHumano() ? ResultadoPartida::Vitoria : ResultadoPartida::Derrota;
    } else {
        resultado = iaPerdeu ? ResultadoPartida::Vitoria : ResultadoPartida::Derrota;
    }
    log.registrar(resultado == ResultadoPartida::Vitoria ? "Vitória!" : "Derrota!");
}
