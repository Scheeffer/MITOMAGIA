#include "Testes.h"

#include "DadosDeTeste.h"

#include "modelo/Alvo.h"
#include "modelo/Carta.h"
#include "modelo/Criatura.h"
#include "modelo/Efeito.h"
#include "modelo/Jogador.h"
#include "modelo/LogPartida.h"
#include "modelo/Partida.h"
#include "modelo/Tesouro.h"
#include "persistencia/Catalogo.h"

#include <string>
#include <vector>

// ------------------- CONSTANTES --- //

const int SEMENTE_PARTIDA = 2026;
const int DRACMAS_DE_TESTE = 10;
const int CARTAS_POR_DECK = 20;
const int MAO_INICIAL = 3;
const int QUANTIDADE_PARTIDAS_SIMULADAS = 30;
const int LIMITE_TURNOS = 200;
const int LIMITE_ACOES_POR_TURNO = 50;

// ------------------- AUXILIARES --- //

/* Indice da ultima carta da mao (onde colocarNaMao() poe a carta) */
int ultimaDaMao(const Jogador& jogador)
{
    return jogador.getMao().quantidade() - 1;
}

/* Soma de vida e escudo: o quanto falta para o heroi morrer */
int resistenciaDoHeroi(const Jogador& jogador)
{
    return jogador.getHeroi().getVida() + jogador.getHeroi().getEscudo();
}

/* Ultima linha do log da partida ("" se o log estiver vazio) */
std::string ultimaLinha(const Partida& partida)
{
    std::vector<std::string> linhas = partida.getLog().ultimas(1);
    return linhas.empty() ? "" : linhas[0];
}

/* Todas as cartas do jogador estao em alguma zona, sem duplicar nem sumir */
bool cartasConservadas(const Jogador& jogador)
{
    int nasZonas = jogador.getDeck().quantidade() + jogador.getMao().quantidade()
                 + jogador.getDescarte().quantidade() + jogador.getMesa().quantidade();
    return nasZonas == jogador.quantidadeCartas();
}

// ------------------- PREPARACAO E TURNO --- //

void testarPreparacao(Verificador& verificador, Catalogo& catalogo)
{
    Partida partida(catalogo, "Perseu", SEMENTE_PARTIDA);
    partida.iniciar();
    Jogador& humano = partida.getHumano();
    Jogador& ia = partida.getIA();

    verificador.verificar(humano.quantidadeCartas() == CARTAS_POR_DECK && ia.quantidadeCartas() == CARTAS_POR_DECK,
                          "cada deck tem 20 cartas (10 neutras + 10 da classe)");
    verificador.verificar(humano.getMao().quantidade() == MAO_INICIAL
                              && humano.getDeck().quantidade() == CARTAS_POR_DECK - MAO_INICIAL
                              && ia.getMao().quantidade() == MAO_INICIAL
                              && ia.getDeck().quantidade() == CARTAS_POR_DECK - MAO_INICIAL,
                          "cada lado comeca com 3 cartas na mao");

    Jogador& primeiro = partida.jogadorDaVez();
    Jogador& segundo = partida.adversarioDe(primeiro);
    int bonus = segundo.getTesouro().getEstoque();
    verificador.verificar(primeiro.getTesouro().getEstoque() == 0 && bonus >= 1 && bonus <= 2,
                          "quem joga em segundo recebe 1 ou 2 Dracmas");

    Carta* trocada = humano.getMao().cartaEm(0);
    partida.trocarCartasMulligan(humano, 0);
    verificador.verificar(humano.getMao().quantidade() == 3 && humano.getMao().cartaEm(0) != trocada
                              && humano.getDeck().contem(trocada),
                          "mulligan troca a carta por outra do deck");

    partida.iniciarTurno();
    verificador.verificar(primeiro.getMao().quantidade() == 4 && primeiro.getTesouro().getRenda() == 1
                              && primeiro.getTesouro().getEstoque() == 1,
                          "inicio do turno: renda 1, recebe a renda e compra 1 carta");

    Carta* mantida = humano.getMao().cartaEm(1);
    partida.trocarCartasMulligan(humano, 1);
    verificador.verificar(humano.getMao().cartaEm(1) == mantida, "nao ha mulligan depois do primeiro turno");

    partida.encerrarTurno();
    verificador.verificar(&partida.jogadorDaVez() == &segundo && partida.getTurno() == 2,
                          "encerrarTurno() passa a vez e inicia o turno do outro");

    partida.desistir();
    verificador.verificar(partida.terminou() && partida.getResultado() == ResultadoPartida::Derrota,
                          "desistir conta como derrota");
}

// ------------------- COMBATE --- //

void testarCombate(Verificador& verificador, Catalogo& catalogo)
{
    {
        Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);

        colocarNaMesa(atual, novaCriatura("Atacante", 3, 3), true);
        colocarNaMesa(outro, novaCriatura("Comum", 1, 1), true);
        colocarNaMesa(outro, novaCriatura("Guarda", 1, 5, true), true);

        verificador.verificar(!partida.atacar(0), "com Provocar na mesa, nao e possivel atacar o heroi");
        verificador.verificar(!partida.atacar(0, 0), "com Provocar na mesa, nao e possivel atacar outra criatura");
        verificador.verificar(partida.atacar(0, 1), "com Provocar na mesa, a criatura com Provocar pode ser atacada");
    }
    {
        Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        atual.getTesouro().receber(DRACMAS_DE_TESTE);

        colocarNaMao(atual, novaCriatura("Lenta", 2, 2));
        bool jogou = partida.jogarCarta(ultimaDaMao(atual), Alvo());
        int indiceLenta = atual.getMesa().quantidade() - 1;
        verificador.verificar(jogou && !partida.atacar(indiceLenta), "criatura recem-jogada nao ataca");

        colocarNaMao(atual, novaCriatura("Rapida", 2, 2, false, true));
        partida.jogarCarta(ultimaDaMao(atual), Alvo());
        int indiceRapida = atual.getMesa().quantidade() - 1;
        verificador.verificar(partida.atacar(indiceRapida), "com Investida, ataca no turno em que entra");
        verificador.verificar(!partida.atacar(indiceRapida), "cada criatura ataca 1 vez por turno");

        partida.encerrarTurno();
        partida.encerrarTurno();
        verificador.verificar(partida.atacar(indiceLenta), "no turno seguinte a criatura ja pode atacar");
    }
    {
        Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);

        Criatura* forte = colocarNaMesa(atual, novaCriatura("Forte", 3, 3), true);
        Criatura* fraca = colocarNaMesa(outro, novaCriatura("Fraca", 2, 2), true);
        partida.atacar(0, 0);
        verificador.verificar(forte->getVida() == 1, "dano mutuo: o atacante tambem recebe dano");
        verificador.verificar(outro.getMesa().estaVazia() && outro.getDescarte().contem(fraca),
                              "criatura com vida 0 e destruida e vai para o descarte");

        Criatura* empate = colocarNaMesa(atual, novaCriatura("Empate", 2, 2), true);
        Criatura* outroEmpate = colocarNaMesa(outro, novaCriatura("Outro empate", 2, 2), true);
        partida.atacar(1, 0);
        verificador.verificar(atual.getDescarte().contem(empate) && outro.getDescarte().contem(outroEmpate),
                              "as duas criaturas morrem quando o dano mutuo zera as duas");
        verificador.verificar(cartasConservadas(atual) && cartasConservadas(outro),
                              "nenhuma carta some ou duplica no combate");
    }
    {
        // Dano causado (tela de resultado): so o dano efetivo, sem o excesso nem o que a Protecao anulou
        Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        atual.getTesouro().receber(DRACMAS_DE_TESTE);

        colocarNaMesa(atual, novaCriatura("Gigante", 5, 5), true);
        colocarNaMesa(outro, novaCriatura("Nanica", 1, 2), true);
        int danoAtual = atual.getDanoCausado();
        int danoOutro = outro.getDanoCausado();
        partida.atacar(0, 0);
        verificador.verificar(atual.getDanoCausado() - danoAtual == 2 && outro.getDanoCausado() - danoOutro == 1,
                              "dano causado conta so a vida que o defensor tinha (2, nao 5) e o contra-ataque (1)");

        Criatura* protegida = colocarNaMesa(outro, novaCriatura("Protegida", 1, 3, false, false, true), true);
        colocarNaMao(atual, copiaDoCatalogo(catalogo, "D1"));
        int antesDoRaio = atual.getDanoCausado();
        partida.jogarCarta(ultimaDaMao(atual), Alvo(*protegida));
        verificador.verificar(atual.getDanoCausado() == antesDoRaio && protegida->getVida() == 3,
                              "dano anulado pela Protecao nao entra no dano causado");
    }
}

// ------------------- EFEITOS E GATILHOS --- //

void testarEfeitos(Verificador& verificador, Catalogo& catalogo)
{
    {
        // Enquanto na mesa: Sacerdote Dizimista
        Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        atual.getTesouro().receber(DRACMAS_DE_TESTE);

        Carta* sacerdote = colocarNaMao(atual, copiaDoCatalogo(catalogo, "D3"));
        partida.jogarCarta(ultimaDaMao(atual), Alvo());
        verificador.verificar(atual.getTesouro().getModificadores().size() == 1
                                  && atual.getTesouro().rendaEfetiva() == atual.getTesouro().getRenda() + 1,
                              "Sacerdote na mesa: +1 de renda");

        colocarNaMesa(outro, novaCriatura("Matador", 5, 5), true);
        partida.encerrarTurno();
        partida.atacar(outro.getMesa().quantidade() - 1, 0);
        verificador.verificar(atual.getDescarte().contem(sacerdote) && atual.getTesouro().getModificadores().empty(),
                              "modificador enquanto na mesa some quando a criatura morre");
    }
    {
        // Por N turnos: Velo de Ouro (+2 Dracmas, +1 de renda por 3 turnos)
        Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        atual.getTesouro().receber(DRACMAS_DE_TESTE);

        colocarNaMao(atual, copiaDoCatalogo(catalogo, "S4"));
        partida.jogarCarta(ultimaDaMao(atual), Alvo());
        verificador.verificar(atual.getTesouro().getEstoque() == DRACMAS_DE_TESTE - 4 + 2
                                  && atual.getTesouro().getModificadores().size() == 1,
                              "Velo de Ouro: paga 4, ganha 2 e registra +1 de renda");
        for (int i = 0; i < 2; i++) {
            partida.encerrarTurno();
            partida.encerrarTurno();
        }
        bool aindaAtivo = atual.getTesouro().getModificadores().size() == 1;
        partida.encerrarTurno();
        partida.encerrarTurno();
        verificador.verificar(aindaAtivo && atual.getTesouro().getModificadores().empty(),
                              "modificador por 3 turnos expira no terceiro turno do dono");
    }
    {
        // Ao morrer: Cerbero Carente causa 2 de dano ao heroi inimigo
        Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        atual.getTesouro().receber(DRACMAS_DE_TESTE);

        Carta* cerbero = colocarNaMao(atual, copiaDoCatalogo(catalogo, "D5"));
        partida.jogarCarta(ultimaDaMao(atual), Alvo());
        colocarNaMesa(outro, novaCriatura("Gigante", 6, 6), true);
        partida.encerrarTurno();
        int antes = resistenciaDoHeroi(outro);
        partida.atacar(outro.getMesa().quantidade() - 1, 0);
        verificador.verificar(atual.getDescarte().contem(cerbero) && antes - resistenciaDoHeroi(outro) == 2,
                              "Ao morrer: Cerbero causa 2 de dano ao heroi inimigo");
    }
    {
        // Ao entrar em campo com alvo: Ciclope Ferreiro (+2 de ataque em criatura aliada)
        Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        atual.getTesouro().receber(DRACMAS_DE_TESTE);

        Criatura* aliada = colocarNaMesa(atual, novaCriatura("Aliada", 1, 1), true);
        colocarNaMao(atual, copiaDoCatalogo(catalogo, "D4"));
        int indice = ultimaDaMao(atual);
        verificador.verificar(!partida.jogarCarta(indice, Alvo()),
                              "com aliada na mesa, o efeito de entrada exige alvo");
        verificador.verificar(!partida.jogarCarta(indice, Alvo(outro.getHeroi())),
                              "Ciclope recusa alvo que nao e criatura aliada");
        verificador.verificar(atual.getTesouro().getEstoque() == DRACMAS_DE_TESTE,
                              "jogada recusada nao cobra Dracmas");
        verificador.verificar(partida.jogarCarta(indice, Alvo(*aliada)) && aliada->getAtaque() == 3,
                              "Ciclope da +2 de ataque na criatura aliada");
    }
    {
        Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        atual.getTesouro().receber(DRACMAS_DE_TESTE);

        colocarNaMao(atual, copiaDoCatalogo(catalogo, "D4"));
        verificador.verificar(partida.jogarCarta(ultimaDaMao(atual), Alvo()) && atual.getMesa().quantidade() == 1,
                              "sem criatura aliada, o Ciclope entra sem o efeito");
    }
    {
        // Feiticos
        Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        atual.getTesouro().receber(DRACMAS_DE_TESTE);

        Carta* raio = colocarNaMao(atual, copiaDoCatalogo(catalogo, "D1"));
        verificador.verificar(!partida.jogarCarta(ultimaDaMao(atual), Alvo()), "feitico com alvo exige alvo");
        int antes = resistenciaDoHeroi(outro);
        partida.jogarCarta(ultimaDaMao(atual), Alvo(outro.getHeroi()));
        verificador.verificar(antes - resistenciaDoHeroi(outro) == 4 && atual.getDescarte().contem(raio),
                              "Raio causa 4 de dano e o feitico vai para o descarte");

        colocarNaMao(atual, copiaDoCatalogo(catalogo, "T3"));
        verificador.verificar(!partida.jogarCarta(ultimaDaMao(atual), Alvo(outro.getHeroi())),
                              "Fogo de Prometeu so aceita criatura como alvo");
        Criatura* vitima = colocarNaMesa(outro, novaCriatura("Vitima", 1, 3), true);
        int maoAntes = atual.getMao().quantidade();
        partida.jogarCarta(ultimaDaMao(atual), Alvo(*vitima));
        verificador.verificar(outro.getDescarte().contem(vitima) && atual.getMao().quantidade() == maoAntes,
                              "Fogo de Prometeu destroi a criatura e compra 1 carta");

        outro.getTesouro().receber(5);
        int estoqueOutro = outro.getTesouro().getEstoque();
        int estoqueAtual = atual.getTesouro().getEstoque();
        colocarNaMao(atual, copiaDoCatalogo(catalogo, "N5"));
        partida.jogarCarta(ultimaDaMao(atual), Alvo());
        verificador.verificar(outro.getTesouro().getEstoque() == estoqueOutro - 3
                                  && atual.getTesouro().getEstoque() == estoqueAtual - 3 + 3,
                              "Imposto do Olimpo rouba 3 Dracmas do adversario");
    }
    {
        // Cura (D2 e T2) e ReduzirRenda (T4)
        Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        atual.getTesouro().receber(DRACMAS_DE_TESTE);

        Heroi& heroi = atual.getHeroi();
        heroi.receberDano(heroi.getEscudo() + 7);
        colocarNaMao(atual, copiaDoCatalogo(catalogo, "D2"));
        partida.jogarCarta(ultimaDaMao(atual), Alvo(heroi));
        verificador.verificar(heroi.getVida() == heroi.getVidaMaxima() - 2,
                              "Nectar Vencido cura 5 de vida do heroi escolhido");

        colocarNaMao(atual, copiaDoCatalogo(catalogo, "T2"));
        partida.jogarCarta(ultimaDaMao(atual), Alvo());
        verificador.verificar(heroi.getVida() == heroi.getVidaMaxima(),
                              "Ninfa de Oceano cura o proprio heroi ao entrar, sem passar da vida maxima");
        std::vector<std::string> ultima = partida.getLog().ultimas(1);
        verificador.verificar(!ultima.empty() && ultima[0].find("recupera 2 de vida") != std::string::npos,
                              "o log da cura mostra o que foi recuperado de fato (2), nao o valor da carta (3)");

        int antes = resistenciaDoHeroi(outro);
        int modificadoresAntes = static_cast<int>(outro.getTesouro().getModificadores().size());
        colocarNaMao(atual, copiaDoCatalogo(catalogo, "T4"));
        partida.jogarCarta(ultimaDaMao(atual), Alvo(outro.getHeroi()));
        const std::vector<ModificadorRenda>& modificadores = outro.getTesouro().getModificadores();
        bool reduziu = static_cast<int>(modificadores.size()) == modificadoresAntes + 1
                       && modificadores.back().getValor() == -1 && modificadores.back().getTurnosRestantes() == 2;
        verificador.verificar(antes - resistenciaDoHeroi(outro) == 2 && reduziu,
                              "Hora do Lanche causa 2 de dano e reduz a renda inimiga em 1 por 2 turnos");
    }
}

// ------------------- TEXTOS DO LOG --- //

/* Singular e plural de Dracma, dono das criaturas no log e aviso do deck refeito */
void testarTextosDoLog(Verificador& verificador, Catalogo& catalogo)
{
    verificador.verificar(textoDracmas(1) == "1 Dracma" && textoDracmas(2) == "2 Dracmas"
                              && textoDracmas(0) == "0 Dracmas",
                          "textoDracmas(): singular so para 1 Dracma");
    Efeito ganhaUm(TipoEfeito::GanharDracmas, 1, Gatilho::AoJogar, TipoAlvo::Nenhum);
    verificador.verificar(ganhaUm.texto() == "ganha 1 Dracma", "texto da carta no singular: ganha 1 Dracma");

    Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
    partida.iniciar();
    partida.iniciarTurno();
    Jogador& atual = partida.jogadorDaVez();
    Jogador& outro = partida.adversarioDe(atual);

    ganhaUm.aplicar(partida, atual, Alvo());
    verificador.verificar(ultimaLinha(partida) == "  " + atual.getNome() + " ganha 1 Dracma",
                          "log no singular: ganha 1 Dracma");

    colocarNaMesa(atual, novaCriatura("Hoplita", 3, 3), true);
    colocarNaMesa(outro, novaCriatura("Hoplita", 1, 1), true);
    partida.atacar(0, 0);
    std::vector<std::string> combate = partida.getLog().ultimas(2);
    verificador.verificar(combate.size() == 2
                              && combate[0] == "Hoplita (" + atual.getNome() + ") ataca Hoplita (" + outro.getNome() + ")",
                          "log do ataque diz de quem e cada criatura");
    verificador.verificar(combate.size() == 2 && combate[1] == "Hoplita (" + outro.getNome() + ") morre",
                          "log da morte sem marca de genero e com o dono");

    Efeito maisRenda(TipoEfeito::AumentarRenda, 1, Gatilho::AoJogar, TipoAlvo::Nenhum, 2);
    maisRenda.aplicar(partida, atual, Alvo());
    verificador.verificar(ultimaLinha(partida) == "  " + atual.getNome() + ": renda +1",
                          "log da renda comeca pelo nome do jogador (\"Voce: renda +1\")");

    atual.getDeck().transferirTudoPara(atual.getDescarte());
    bool precisava = atual.precisaRefazerDeck();
    partida.comprarCarta(atual);
    std::vector<std::string> compra = partida.getLog().ultimas(2);
    verificador.verificar(precisava && !atual.precisaRefazerDeck() && compra.size() == 2
                              && compra[0] == atual.getNome() + " embaralha o descarte, que vira o novo deck",
                          "deck vazio: o log avisa que o descarte virou o novo deck");
}

// ------------------- CONSULTAS DAS ACOES --- //

/* As consultas usadas pela interface dao a mesma resposta que as acoes */
void testarConsultas(Verificador& verificador, Catalogo& catalogo)
{
    Partida partida(catalogo, "Zeus", SEMENTE_PARTIDA);
    partida.iniciar();
    partida.iniciarTurno();
    Jogador& atual = partida.jogadorDaVez();
    Jogador& outro = partida.adversarioDe(atual);

    colocarNaMao(atual, copiaDoCatalogo(catalogo, "D1"));
    int indiceRaio = ultimaDaMao(atual);
    int estoqueAntes = atual.getTesouro().getEstoque();
    bool podia = partida.podeJogarCarta(indiceRaio, Alvo(outro.getHeroi()));
    bool jogou = partida.jogarCarta(indiceRaio, Alvo(outro.getHeroi()));
    verificador.verificar(!podia && !jogou && atual.getTesouro().getEstoque() == estoqueAntes
                              && atual.getMao().quantidade() == indiceRaio + 1,
                          "sem Dracmas: podeJogarCarta() e jogarCarta() recusam e nada muda");

    atual.getTesouro().receber(DRACMAS_DE_TESTE);
    verificador.verificar(!partida.podeJogarCarta(indiceRaio, Alvo())
                              && partida.podeJogarCarta(indiceRaio, Alvo(outro.getHeroi())),
                          "feitico com alvo: podeJogarCarta() exige um alvo valido");

    colocarNaMesa(atual, novaCriatura("Atacante", 2, 2), true);
    colocarNaMesa(outro, novaCriatura("Comum", 1, 1), true);
    colocarNaMesa(outro, novaCriatura("Guarda", 1, 3, true), true);
    verificador.verificar(!partida.podeAtacar(0) && !partida.podeAtacar(0, 0) && partida.podeAtacar(0, 1),
                          "podeAtacar() segue a regra do Provocar, como atacar()");
    verificador.verificar(partida.podeUsarPoder(Alvo(outro.getHeroi())) && !partida.podeUsarPoder(Alvo()),
                          "podeUsarPoder() ignora Provocar, mas exige um alvo em jogo");

    partida.desistir();
    verificador.verificar(!partida.podeJogarCarta(indiceRaio, Alvo(outro.getHeroi())) && !partida.podeAtacar(0, 1)
                              && !partida.podeUsarPoder(Alvo(outro.getHeroi())),
                          "partida terminada: nenhuma acao e permitida");
}

// ------------------- PARTIDAS SIMULADAS --- //

/* O humano so encerra o turno; a IA joga sozinha uma acao por chamada */
void testarPartidasSimuladas(Verificador& verificador, Catalogo& catalogo)
{
    bool todasTerminaram = true;
    bool iaVenceuTodas = true;
    bool iaNaoTravou = true;
    bool cartasIntactas = true;

    for (int semente = 1; semente <= QUANTIDADE_PARTIDAS_SIMULADAS; semente++) {
        std::string personagem = catalogo.heroiEm(semente % catalogo.quantidadeHerois()).getPersonagem();
        Partida partida(catalogo, personagem, semente);
        partida.iniciar();
        partida.iniciarTurno();

        while (!partida.terminou() && partida.getTurno() < LIMITE_TURNOS) {
            if (!partida.ehVezDoHumano()) {
                int acoes = 0;
                while (acoes < LIMITE_ACOES_POR_TURNO && partida.getIA().executarProximaAcao(partida)) {
                    acoes++;
                }
                if (acoes >= LIMITE_ACOES_POR_TURNO) {
                    iaNaoTravou = false;
                }
            }
            partida.encerrarTurno();
        }

        if (!partida.terminou()) {
            todasTerminaram = false;
        }
        if (partida.getResultado() != ResultadoPartida::Derrota) {
            iaVenceuTodas = false;
        }
        if (!cartasConservadas(partida.getHumano()) || !cartasConservadas(partida.getIA())) {
            cartasIntactas = false;
        }
    }

    verificador.verificar(todasTerminaram, "30 partidas simuladas terminam antes de 200 turnos");
    verificador.verificar(iaVenceuTodas, "com o humano so encerrando o turno, a IA vence todas");
    verificador.verificar(iaNaoTravou, "a IA sempre termina o turno (nenhum laco infinito)");
    verificador.verificar(cartasIntactas, "ao fim das partidas, nenhuma carta sumiu ou duplicou");

    // Semente fixa reproduz a partida (RNF08)
    Partida primeira(catalogo, "Hades", SEMENTE_PARTIDA);
    Partida segunda(catalogo, "Hades", SEMENTE_PARTIDA);
    primeira.iniciar();
    segunda.iniciar();
    bool mesmaMao = primeira.getHumano().getMao().quantidade() == segunda.getHumano().getMao().quantidade();
    for (int i = 0; mesmaMao && i < primeira.getHumano().getMao().quantidade(); i++) {
        mesmaMao = *primeira.getHumano().getMao().cartaEm(i) == *segunda.getHumano().getMao().cartaEm(i);
    }
    verificador.verificar(mesmaMao && primeira.getIA().getHeroi().getPersonagem()
                                          == segunda.getIA().getHeroi().getPersonagem(),
                          "mesma semente: mesmo heroi da IA e mesma mao inicial");
}

// ------------------- PONTO DE ENTRADA DO GRUPO --- //

void testarPartida(Verificador& verificador)
{
    Catalogo catalogo;
    preencherCatalogo(catalogo);

    verificador.secao("Partida: preparacao e turno");
    testarPreparacao(verificador, catalogo);

    verificador.secao("Partida: combate");
    testarCombate(verificador, catalogo);

    verificador.secao("Partida: efeitos e gatilhos");
    testarEfeitos(verificador, catalogo);

    verificador.secao("Partida: textos do log");
    testarTextosDoLog(verificador, catalogo);

    verificador.secao("Partida: consultas usadas pela interface");
    testarConsultas(verificador, catalogo);

    verificador.secao("Partida: simulacao contra a IA");
    testarPartidasSimuladas(verificador, catalogo);
}
