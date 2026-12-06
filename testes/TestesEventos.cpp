#include "Testes.h"

#include "DadosDeTeste.h"

#include "modelo/Alvo.h"
#include "modelo/Atributos.h"
#include "modelo/Carta.h"
#include "modelo/Criatura.h"
#include "modelo/EventoBatalha.h"
#include "modelo/Heroi.h"
#include "modelo/Jogador.h"
#include "modelo/LogPartida.h"
#include "modelo/Mesa.h"
#include "modelo/Partida.h"
#include "modelo/PilhaDeCartas.h"
#include "modelo/Tesouro.h"
#include "persistencia/Catalogo.h"

#include <string>
#include <vector>

// ------------------- CONSTANTES --- //

const int SEMENTE_EVENTOS = 2026;
const int DRACMAS_EXTRAS = 10;
const int ESCUDO_RESTANTE = 2;
const int LIMITE_ACOES_DA_IA = 50;
const int LIMITE_TURNOS_SIMULADOS = 200;

// ------------------- AUXILIARES --- //

/* Partida ja no primeiro turno, com Dracmas de sobra para quem esta na vez */
void prepararPartida(Partida& partida)
{
    partida.iniciar();
    partida.iniciarTurno();
    partida.jogadorDaVez().getTesouro().receber(DRACMAS_EXTRAS);
}

/* O evento tem o tipo, a quantidade e o alvo (criatura) esperados */
bool eventoNaCriatura(const EventoBatalha& evento, TipoEventoBatalha tipo, int quantidade, const Criatura* criatura)
{
    return evento.getTipo() == tipo && evento.getQuantidade() == quantidade
        && evento.getAlvo().getCriatura() == criatura;
}

/* O evento tem o tipo, a quantidade e o alvo (heroi) esperados */
bool eventoNoHeroi(const EventoBatalha& evento, TipoEventoBatalha tipo, int quantidade, const Heroi* heroi)
{
    return evento.getTipo() == tipo && evento.getQuantidade() == quantidade && evento.getAlvo().getHeroi() == heroi;
}

/* Joga a partida inteira: o humano so encerra o turno, a IA age pela Partida. Devolve o log completo */
std::vector<std::string> simularComAcaoAutomatica(Catalogo& catalogo, const std::string& personagem, int semente)
{
    Partida partida(catalogo, personagem, semente);
    partida.iniciar();
    partida.iniciarTurno();
    while (!partida.terminou() && partida.getTurno() < LIMITE_TURNOS_SIMULADOS) {
        int acoes = 0;
        while (acoes < LIMITE_ACOES_DA_IA && partida.executarAcaoAutomatica()) {
            acoes++;
        }
        partida.encerrarTurno();
    }
    return partida.getLog().ultimas(partida.getLog().quantidade());
}

// ------------------- TEXTO DOS EVENTOS --- //

void testarTextoDosEventos(Verificador& verificador)
{
    EventoBatalha dano(Alvo(), TipoEventoBatalha::DanoVida, 3);
    EventoBatalha escudo(Alvo(), TipoEventoBatalha::DanoEscudo, 2);
    EventoBatalha cura(Alvo(), TipoEventoBatalha::Cura, 2);
    EventoBatalha bonus(Alvo(), Atributos(2, 0));
    EventoBatalha protecao(Alvo(), TipoEventoBatalha::ProtecaoPerdida, 0);

    verificador.verificar(dano.texto() == "−3" && escudo.texto() == "−2" && cura.texto() == "+2",
                          "texto dos baloes de dano, escudo e cura: \"-3\", \"-2\" e \"+2\"");
    verificador.verificar(bonus.getTipo() == TipoEventoBatalha::Bonus && bonus.getBonus() == Atributos(2, 0)
                              && bonus.texto() == "+2/+0",
                          "o construtor com Atributos cria um Bonus, com os dois numeros no texto (\"+2/+0\")");
    verificador.verificar(protecao.texto() == "−Proteção", "texto da Protecao perdida: \"-Protecao\", sem numero");
}

// ------------------- DANO, ESCUDO E PROTECAO --- //

void testarEventosDeDano(Verificador& verificador, Catalogo& catalogo)
{
    {
        Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
        prepararPartida(partida);
        Jogador& atual = partida.jogadorDaVez();
        Heroi& heroiInimigo = partida.adversarioDe(atual).getHeroi();
        Alvo alvoHeroi(heroiInimigo);

        // Deixa o escudo em 2 e confere um golpe de 5: escudo 2, depois vida 3
        partida.causarDano(atual, alvoHeroi, heroiInimigo.getEscudo() - ESCUDO_RESTANTE);
        partida.consumirEventos();
        partida.causarDano(atual, alvoHeroi, 5);
        std::vector<EventoBatalha> eventos = partida.consumirEventos();
        verificador.verificar(eventos.size() == 2
                                  && eventoNoHeroi(eventos[0], TipoEventoBatalha::DanoEscudo, 2, &heroiInimigo)
                                  && eventoNoHeroi(eventos[1], TipoEventoBatalha::DanoVida, 3, &heroiInimigo),
                              "dano 5 com escudo 2: DanoEscudo 2 e depois DanoVida 3");
    }
    {
        Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
        prepararPartida(partida);
        Jogador& atual = partida.jogadorDaVez();
        Heroi& heroiInimigo = partida.adversarioDe(atual).getHeroi();

        partida.causarDano(atual, Alvo(heroiInimigo), 3);
        std::vector<EventoBatalha> eventos = partida.consumirEventos();
        verificador.verificar(eventos.size() == 1
                                  && eventoNoHeroi(eventos[0], TipoEventoBatalha::DanoEscudo, 3, &heroiInimigo),
                              "golpe que so tira escudo: um unico DanoEscudo");
    }
    {
        Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
        prepararPartida(partida);
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        Criatura* protegida = colocarNaMesa(outro, novaCriatura("Protegida", 1, 3, false, false, true), true);

        partida.causarDano(atual, Alvo(*protegida), 3);
        std::vector<EventoBatalha> eventos = partida.consumirEventos();
        verificador.verificar(eventos.size() == 1
                                  && eventoNaCriatura(eventos[0], TipoEventoBatalha::ProtecaoPerdida, 0, protegida),
                              "Protecao absorve o golpe: so ProtecaoPerdida, sem \"-0\"");
    }
    {
        Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
        prepararPartida(partida);
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        Criatura* atacante = colocarNaMesa(atual, novaCriatura("Atacante", 3, 3), true);
        Criatura* defensor = colocarNaMesa(outro, novaCriatura("Defensor", 2, 4), true);

        partida.atacar(0, 0);
        std::vector<EventoBatalha> eventos = partida.consumirEventos();
        verificador.verificar(eventos.size() == 2
                                  && eventoNaCriatura(eventos[0], TipoEventoBatalha::DanoVida, 3, defensor)
                                  && eventoNaCriatura(eventos[1], TipoEventoBatalha::DanoVida, 2, atacante),
                              "dano mutuo: um evento em cada criatura, primeiro o do defensor");
    }
    {
        Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
        prepararPartida(partida);
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        colocarNaMesa(atual, novaCriatura("Gigante", 5, 5), true);
        Criatura* fraca = colocarNaMesa(outro, novaCriatura("Fraca", 1, 2), true);

        partida.atacar(0, 0);
        std::vector<EventoBatalha> eventos = partida.consumirEventos();
        verificador.verificar(!eventos.empty() && eventoNaCriatura(eventos[0], TipoEventoBatalha::DanoVida, 2, fraca)
                                  && outro.getDescarte().contem(fraca),
                              "criatura que morre: DanoVida com a vida perdida de fato (2, nao 5), e o alvo e a "
                              "carta que foi para o descarte");
    }
    {
        Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
        prepararPartida(partida);
        Jogador& dono = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(dono);
        // O Cerbero (D5) entra pelo caminho normal; na mesa ele ja e uma Criatura
        colocarNaMao(dono, copiaDoCatalogo(catalogo, "D5"));
        partida.jogarCarta(dono.getMao().quantidade() - 1, Alvo());
        Criatura* cerbero = dono.getMesa().criaturaEm(dono.getMesa().quantidade() - 1);
        partida.encerrarTurno();
        Criatura* atacante = colocarNaMesa(outro, novaCriatura("Carrasco", 6, 6), true);
        partida.consumirEventos();

        partida.atacar(outro.getMesa().quantidade() - 1, dono.getMesa().quantidade() - 1);
        std::vector<EventoBatalha> eventos = partida.consumirEventos();
        // Ao morrer: 2 de dano no heroi inimigo do dono do Cerbero, que e o heroi de quem atacou
        bool ordemCerta = eventos.size() >= 3
                       && eventoNaCriatura(eventos[0], TipoEventoBatalha::DanoVida, 5, cerbero)
                       && eventoNaCriatura(eventos[1], TipoEventoBatalha::DanoVida, 5, atacante)
                       && eventos[2].getAlvo().getHeroi() == &outro.getHeroi();
        verificador.verificar(ordemCerta, "\"Ao morrer\" do Cerbero: o evento dele sai depois dos eventos da morte");
    }
    {
        Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
        prepararPartida(partida);
        Jogador& atual = partida.jogadorDaVez();
        Heroi& heroiInimigo = partida.adversarioDe(atual).getHeroi();
        int danoPoder = atual.getHeroi().getDanoPoder();

        partida.usarPoder(Alvo(heroiInimigo));
        std::vector<EventoBatalha> eventos = partida.consumirEventos();
        verificador.verificar(eventos.size() == 1
                                  && eventoNoHeroi(eventos[0], TipoEventoBatalha::DanoEscudo, danoPoder, &heroiInimigo),
                              "poder do heroi gera o evento no alvo (dano no escudo do heroi inimigo)");
    }
    {
        Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
        prepararPartida(partida);
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        Criatura* alvo = colocarNaMesa(outro, novaCriatura("Alvo", 1, 5), true);
        colocarNaMao(atual, copiaDoCatalogo(catalogo, "T4"));

        partida.jogarCarta(atual.getMao().quantidade() - 1, Alvo(*alvo));
        std::vector<EventoBatalha> eventos = partida.consumirEventos();
        verificador.verificar(eventos.size() == 1 && eventoNaCriatura(eventos[0], TipoEventoBatalha::DanoVida, 2, alvo),
                              "feitico com dois efeitos (T4): so o dano vira evento; a renda nao tem balao");
    }
}

// ------------------- CURA E BONUS --- //

void testarEventosDeCuraEBonus(Verificador& verificador, Catalogo& catalogo)
{
    Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
    prepararPartida(partida);
    Jogador& atual = partida.jogadorDaVez();
    Criatura* ferida = colocarNaMesa(atual, novaCriatura("Ferida", 1, 5), true);

    partida.causarDano(partida.adversarioDe(atual), Alvo(*ferida), 2);
    partida.consumirEventos();
    int recuperado = partida.curar(Alvo(*ferida), 5);
    std::vector<EventoBatalha> eventos = partida.consumirEventos();
    verificador.verificar(recuperado == 2 && eventos.size() == 1
                              && eventoNaCriatura(eventos[0], TipoEventoBatalha::Cura, 2, ferida),
                          "cura limitada pela vida maxima: Cura 2, nao 5");

    recuperado = partida.curar(Alvo(*ferida), 5);
    verificador.verificar(recuperado == 0 && partida.consumirEventos().empty(),
                          "cura em vida cheia nao gera evento");

    partida.aplicarBuff(*ferida, Atributos(2, 0));
    eventos = partida.consumirEventos();
    verificador.verificar(eventos.size() == 1 && eventos[0].getTipo() == TipoEventoBatalha::Bonus
                              && eventos[0].getAlvo().getCriatura() == ferida
                              && eventos[0].getBonus() == Atributos(2, 0) && ferida->getAtaque() == 3,
                          "bonus 2/0: um evento Bonus com os dois numeros, e o ataque sobe");

    colocarNaMao(atual, copiaDoCatalogo(catalogo, "S2"));
    partida.jogarCarta(atual.getMao().quantidade() - 1, Alvo(*ferida));
    eventos = partida.consumirEventos();
    verificador.verificar(eventos.size() == 1 && eventos[0].getBonus() == Atributos(1, 1),
                          "Treino com Quiron (S2) gera o Bonus +1/+1 pelo mesmo caminho");
}

// ------------------- CONSUMO, RECUSA E ACAO AUTOMATICA --- //

void testarConsumoDosEventos(Verificador& verificador, Catalogo& catalogo)
{
    {
        Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
        prepararPartida(partida);
        Jogador& atual = partida.jogadorDaVez();
        colocarNaMesa(atual, novaCriatura("Atacante", 2, 2), true);

        partida.consumirEventos();
        bool recusada = !partida.atacar(0, 0) && !partida.usarPoder(Alvo()) && !partida.jogarCarta(99, Alvo());
        verificador.verificar(recusada && partida.consumirEventos().empty(), "acao recusada nao gera evento");

        partida.atacar(0);
        verificador.verificar(!partida.consumirEventos().empty() && partida.consumirEventos().empty(),
                              "consumirEventos() devolve os eventos e esvazia a lista");
    }
    {
        Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
        partida.iniciar();
        partida.iniciarTurno();
        if (partida.ehVezDoHumano()) {
            verificador.verificar(!partida.executarAcaoAutomatica() && partida.consumirEventos().empty(),
                                  "na vez do humano, executarAcaoAutomatica() nao faz nada");
            partida.encerrarTurno();
        } else {
            partida.encerrarTurno();
            verificador.verificar(!partida.executarAcaoAutomatica() && partida.consumirEventos().empty(),
                                  "na vez do humano, executarAcaoAutomatica() nao faz nada");
            partida.encerrarTurno();
        }

        // Vez da IA, com uma criatura pronta e a mesa do humano vazia: em algum momento ela ataca o heroi
        Heroi& heroiHumano = partida.getHumano().getHeroi();
        colocarNaMesa(partida.getIA(), novaCriatura("Lobo", 3, 3), true);
        bool atingiuHeroi = false;
        int acoes = 0;
        while (acoes < LIMITE_ACOES_DA_IA && partida.executarAcaoAutomatica()) {
            std::vector<EventoBatalha> eventos = partida.consumirEventos();
            for (int i = 0; i < static_cast<int>(eventos.size()); i++) {
                if (eventos[i].getAlvo().getHeroi() == &heroiHumano) {
                    atingiuHeroi = true;
                }
            }
            acoes++;
        }
        verificador.verificar(atingiuHeroi, "executarAcaoAutomatica(): as acoes da IA geram eventos como as do jogador");
    }

    // Mesma semente, mesmas jogadas: a IA agindo pela Partida e deterministica
    bool iguais = true;
    for (int semente = 1; semente <= 5; semente++) {
        std::string personagem = catalogo.heroiEm(semente % catalogo.quantidadeHerois()).getPersonagem();
        iguais = iguais && simularComAcaoAutomatica(catalogo, personagem, semente)
                               == simularComAcaoAutomatica(catalogo, personagem, semente);
    }
    verificador.verificar(iguais, "mesma semente: a partida inteira com a IA se repete linha a linha no log");
}

// ------------------- ESTATISTICA DE DANO CAUSADO --- //

void testarDanoCausadoSoNoAdversario(Verificador& verificador, Catalogo& catalogo)
{
    Partida partida(catalogo, "Zeus", SEMENTE_EVENTOS);
    prepararPartida(partida);
    Jogador& atual = partida.jogadorDaVez();
    Jogador& outro = partida.adversarioDe(atual);
    Criatura* aliada = colocarNaMesa(atual, novaCriatura("Aliada", 1, 6), true);

    int danoAntes = atual.getDanoCausado();
    int resistenciaAntes = atual.getHeroi().getVida() + atual.getHeroi().getEscudo();
    colocarNaMao(atual, copiaDoCatalogo(catalogo, "D1"));
    partida.jogarCarta(atual.getMao().quantidade() - 1, Alvo(atual.getHeroi()));
    int resistenciaDepois = atual.getHeroi().getVida() + atual.getHeroi().getEscudo();
    verificador.verificar(resistenciaDepois == resistenciaAntes - 4 && atual.getDanoCausado() == danoAntes,
                          "feitico no proprio heroi: o heroi apanha, mas o dano causado nao muda");

    partida.usarPoder(Alvo(*aliada));
    verificador.verificar(aliada->getVida() < 6 && atual.getDanoCausado() == danoAntes,
                          "poder na propria criatura nao entra no dano causado");

    partida.encerrarTurno();
    partida.encerrarTurno();
    partida.jogadorDaVez().getTesouro().receber(DRACMAS_EXTRAS);
    int danoPoder = atual.getHeroi().getDanoPoder();
    partida.usarPoder(Alvo(outro.getHeroi()));
    verificador.verificar(atual.getDanoCausado() == danoAntes + danoPoder,
                          "poder no heroi inimigo soma o dano efetivo ao dano causado");
}

// ------------------- PONTO DE ENTRADA DO GRUPO --- //

void testarEventos(Verificador& verificador)
{
    Catalogo catalogo;
    preencherCatalogo(catalogo);

    verificador.secao("Eventos de batalha: texto dos baloes");
    testarTextoDosEventos(verificador);

    verificador.secao("Eventos de batalha: dano, escudo e Protecao");
    testarEventosDeDano(verificador, catalogo);

    verificador.secao("Eventos de batalha: cura e bonus");
    testarEventosDeCuraEBonus(verificador, catalogo);

    verificador.secao("Eventos de batalha: consumo, recusa e acao automatica");
    testarConsumoDosEventos(verificador, catalogo);

    verificador.secao("Partida: dano causado so no adversario");
    testarDanoCausadoSoNoAdversario(verificador, catalogo);
}
