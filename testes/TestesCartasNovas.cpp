#include "Testes.h"

#include "DadosDeTeste.h"

#include "modelo/Alvo.h"
#include "modelo/Carta.h"
#include "modelo/Criatura.h"
#include "modelo/Efeito.h"
#include "modelo/Heroi.h"
#include "modelo/Jogador.h"
#include "modelo/JogadorHumano.h"
#include "modelo/Mesa.h"
#include "modelo/Partida.h"
#include "modelo/PilhaDeCartas.h"
#include "modelo/Tesouro.h"
#include "persistencia/Catalogo.h"

#include <fstream>
#include <string>
#include <vector>

// ------------------- CONSTANTES --- //

const char* const CARTAS_DO_JOGO = "dados/cartas.txt";
const char* const HEROIS_DO_JOGO = "dados/herois.txt";
const char INICIO_DE_COMENTARIO = '#';

const int TAMANHO_ESPERADO_DO_DECK = 20;
const int METADE_DO_DECK = 10;
const int SEMENTE_CARTAS_NOVAS = 2026;
const int DRACMAS_DE_SOBRA = 10;
const int DANO_QUE_MATA = 50;

// ------------------- AUXILIARES --- //

/* Linhas de dados do arquivo: sem as vazias e sem os comentarios */
int contarLinhasDeDados(const std::string& caminho)
{
    std::ifstream arquivo(caminho);
    std::string linha;
    int quantidade = 0;
    while (std::getline(arquivo, linha)) {
        bool vazia = linha.empty() || linha == "\r";
        if (!vazia && linha[0] != INICIO_DE_COMENTARIO) {
            quantidade++;
        }
    }
    return quantidade;
}

/* true se o ponteiro e um dos modelos do catalogo (o deck so pode ter copias) */
bool ehModeloDoCatalogo(const Catalogo& catalogo, const Carta* carta)
{
    for (int i = 0; i < catalogo.quantidadeModelos(); i++) {
        if (catalogo.modeloEm(i) == carta) {
            return true;
        }
    }
    return false;
}

/* Valor do primeiro efeito da carta no catalogo: o teste acompanha os ajustes de equilibrio */
int valorDoEfeito(const Catalogo& catalogo, const std::string& id, int posicao)
{
    Carta* copia = copiaDoCatalogo(catalogo, id);
    int valor = copia->getEfeitos()[posicao].getValor();
    delete copia;
    return valor;
}

/* Joga a carta (do catalogo) no turno de quem esta na vez, com Dracmas de sobra */
bool jogarDoCatalogo(Partida& partida, const Catalogo& catalogo, const std::string& id, const Alvo& alvo)
{
    Jogador& jogador = partida.jogadorDaVez();
    jogador.getTesouro().receber(DRACMAS_DE_SOBRA);
    colocarNaMao(jogador, copiaDoCatalogo(catalogo, id));
    return partida.jogarCarta(jogador.getMao().quantidade() - 1, alvo);
}

// ------------------- DECK DE 20 --- //

void testarDeckDeVinte(Verificador& verificador)
{
    Catalogo catalogo;
    catalogo.carregar(CARTAS_DO_JOGO, HEROIS_DO_JOGO);
    verificador.verificar(contarLinhasDeDados(CARTAS_DO_JOGO) == catalogo.quantidadeModelos(),
                          "nenhuma linha do cartas.txt e ignorada na leitura");

    std::vector<ClasseHeroi> classes;
    classes.push_back(ClasseHeroi::Deus);
    classes.push_back(ClasseHeroi::Semideus);
    classes.push_back(ClasseHeroi::Tita);
    bool tamanhoCerto = true;
    bool metadeNeutra = true;
    bool semRepetidas = true;
    bool soCopias = true;
    for (int c = 0; c < static_cast<int>(classes.size()); c++) {
        JogadorHumano jogador("Teste", catalogo.heroiEm(0));
        catalogo.montarDeck(jogador, classes[c]);
        const PilhaDeCartas& deck = jogador.getDeck();
        tamanhoCerto = tamanhoCerto && deck.quantidade() == TAMANHO_ESPERADO_DO_DECK
                    && jogador.quantidadeCartas() == TAMANHO_ESPERADO_DO_DECK;
        int neutras = 0;
        for (int i = 0; i < deck.quantidade(); i++) {
            if (deck.cartaEm(i)->getClasse() == ClasseCarta::Neutra) {
                neutras++;
            }
            soCopias = soCopias && !ehModeloDoCatalogo(catalogo, deck.cartaEm(i));
            for (int j = i + 1; j < deck.quantidade(); j++) {
                semRepetidas = semRepetidas && !(*deck.cartaEm(i) == *deck.cartaEm(j));
            }
        }
        metadeNeutra = metadeNeutra && neutras == METADE_DO_DECK;
    }
    verificador.verificar(tamanhoCerto, "o deck de cada classe tem 20 cartas, e o Jogador e dono das 20");
    verificador.verificar(metadeNeutra, "metade do deck (10) e neutra; a outra metade e da classe");
    verificador.verificar(semRepetidas, "sem sorteio: nenhuma carta se repete no deck");
    verificador.verificar(soCopias, "cada carta do deck e uma copia (clonar), nunca o modelo do Catalogo");
}

// ------------------- TEXTO DAS 20 CARTAS NOVAS --- //

void conferirTexto(Verificador& verificador, const Catalogo& catalogo, const std::string& id,
                   const std::string& esperado)
{
    Carta* carta = copiaDoCatalogo(catalogo, id);
    verificador.verificar(carta != nullptr && carta->texto() == esperado, "texto da " + id + ": \"" + esperado + "\"");
    delete carta;
}

void testarTextosDasCartasNovas(Verificador& verificador)
{
    Catalogo catalogo;
    catalogo.carregar(CARTAS_DO_JOGO, HEROIS_DO_JOGO);

    conferirTexto(verificador, catalogo, "N6", "Ao entrar em campo: causa 1 de dano a um alvo");
    conferirTexto(verificador, catalogo, "N7", "causa 2 de dano a uma criatura");
    conferirTexto(verificador, catalogo, "N8", "Ao entrar em campo: rouba 1 Dracma do adversário");
    conferirTexto(verificador, catalogo, "N9", "Ao entrar em campo: compra 1 carta");
    conferirTexto(verificador, catalogo, "N10", "");

    conferirTexto(verificador, catalogo, "D6", "Ao entrar em campo: cura 2 de vida de um alvo");
    conferirTexto(verificador, catalogo, "D7", "Ao entrar em campo: compra 1 carta");
    conferirTexto(verificador, catalogo, "D8", "Ao entrar em campo: causa 2 de dano ao herói inimigo");
    conferirTexto(verificador, catalogo, "D9", "causa 3 de dano a um alvo; causa 2 de dano ao herói inimigo");
    conferirTexto(verificador, catalogo, "D10", "Ao morrer: cura 6 de vida do seu herói");

    conferirTexto(verificador, catalogo, "S6", "Investida");
    conferirTexto(verificador, catalogo, "S7", "+1 de ataque em uma criatura aliada; compra 1 carta");
    conferirTexto(verificador, catalogo, "S8",
                  "Investida; Ao entrar em campo: +1/+1 permanente em uma criatura aliada");
    conferirTexto(verificador, catalogo, "S9", "Proteção; Ao entrar em campo: compra 1 carta");
    conferirTexto(verificador, catalogo, "S10", "Ao morrer: causa 3 de dano ao herói inimigo");

    conferirTexto(verificador, catalogo, "T6", "Provocar");
    conferirTexto(verificador, catalogo, "T7", "-1 de renda do adversário por 2 turnos; compra 1 carta");
    conferirTexto(verificador, catalogo, "T8", "Provocar");
    conferirTexto(verificador, catalogo, "T9", "Enquanto estiver na mesa: -1 de renda do adversário");
    conferirTexto(verificador, catalogo, "T10", "+3 de vida em uma criatura aliada; cura 3 de vida do seu herói");
}

// ------------------- EFEITOS PELA PARTIDA --- //

/* As cartas novas so combinam mecanicas que ja existiam; aqui as combinacoes novas sao jogadas de verdade */
void testarEfeitosDasCartasNovas(Verificador& verificador)
{
    Catalogo catalogo;
    preencherCatalogo(catalogo);
    {
        // Ira Divina Parcelada: um efeito no alvo escolhido e outro sempre no heroi inimigo
        Partida partida(catalogo, "Zeus", SEMENTE_CARTAS_NOVAS);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        Criatura* alvo = colocarNaMesa(outro, novaCriatura("Alvo", 1, 20), true);
        int resistencia = outro.getHeroi().getVida() + outro.getHeroi().getEscudo();
        bool jogou = jogarDoCatalogo(partida, catalogo, "D9", Alvo(*alvo));
        verificador.verificar(jogou && alvo->getVida() == 20 - valorDoEfeito(catalogo, "D9", 0)
                                  && outro.getHeroi().getVida() + outro.getHeroi().getEscudo()
                                         == resistencia - valorDoEfeito(catalogo, "D9", 1),
                              "Ira Divina (D9): dano no alvo escolhido e, em seguida, no heroi inimigo");
    }
    {
        // Fenix: ao morrer, cura o heroi do dono
        Partida partida(catalogo, "Zeus", SEMENTE_CARTAS_NOVAS);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        jogarDoCatalogo(partida, catalogo, "D10", Alvo());
        int fenix = atual.getMesa().quantidade() - 1;
        partida.causarDano(outro, Alvo(atual.getHeroi()), atual.getHeroi().getEscudo() + 10);
        int vidaFerida = atual.getHeroi().getVida();
        partida.encerrarTurno();
        colocarNaMesa(outro, novaCriatura("Carrasco", DANO_QUE_MATA, DANO_QUE_MATA), true);
        partida.atacar(outro.getMesa().quantidade() - 1, fenix);
        verificador.verificar(atual.getHeroi().getVida() == vidaFerida + valorDoEfeito(catalogo, "D10", 0),
                              "Fenix (D10): ao morrer, cura o heroi do dono dela");
    }
    {
        // Cavalo de Troia: ao morrer no turno do dono, o dano vai para o heroi inimigo
        Partida partida(catalogo, "Zeus", SEMENTE_CARTAS_NOVAS);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        jogarDoCatalogo(partida, catalogo, "S10", Alvo());
        int cavalo = atual.getMesa().quantidade() - 1;
        partida.encerrarTurno();
        colocarNaMesa(outro, novaCriatura("Muralha", DANO_QUE_MATA, DANO_QUE_MATA), true);
        int resistencia = outro.getHeroi().getVida() + outro.getHeroi().getEscudo();
        partida.atacar(outro.getMesa().quantidade() - 1, cavalo);
        verificador.verificar(outro.getHeroi().getVida() + outro.getHeroi().getEscudo()
                                  == resistencia - valorDoEfeito(catalogo, "S10", 0),
                              "Cavalo de Troia (S10): ao morrer, causa dano ao heroi inimigo do dono");
    }
    {
        // Cobrador de Pedagio: reduz a renda do adversario so enquanto esta na mesa
        Partida partida(catalogo, "Zeus", SEMENTE_CARTAS_NOVAS);
        partida.iniciar();
        for (int turno = 1; turno <= 9; turno++) {
            if (turno == 1) {
                partida.iniciarTurno();
            } else {
                partida.encerrarTurno();
            }
        }
        Jogador& atual = partida.jogadorDaVez();
        Jogador& outro = partida.adversarioDe(atual);
        int rendaAntes = outro.getTesouro().rendaEfetiva();
        jogarDoCatalogo(partida, catalogo, "T9", Alvo());
        int rendaCobrada = outro.getTesouro().rendaEfetiva();
        Criatura* cobrador = atual.getMesa().criaturaEm(atual.getMesa().quantidade() - 1);
        partida.encerrarTurno();
        colocarNaMesa(outro, novaCriatura("Devedor", DANO_QUE_MATA, DANO_QUE_MATA), true);
        int rendaNoTurno = outro.getTesouro().rendaEfetiva();
        partida.atacar(outro.getMesa().quantidade() - 1, atual.getMesa().quantidade() - 1);
        verificador.verificar(rendaCobrada == rendaAntes - 1 && !atual.getMesa().contem(cobrador)
                                  && outro.getTesouro().rendaEfetiva() == rendaNoTurno + 1,
                              "Cobrador de Pedagio (T9): -1 de renda do adversario, que volta quando ele morre");
    }
    {
        // Colo de Gaia: fortalece a criatura escolhida e cura o proprio heroi
        Partida partida(catalogo, "Zeus", SEMENTE_CARTAS_NOVAS);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        Criatura* aliada = colocarNaMesa(atual, novaCriatura("Aliada", 2, 2), true);
        partida.causarDano(partida.adversarioDe(atual), Alvo(atual.getHeroi()), atual.getHeroi().getEscudo() + 10);
        int vidaFerida = atual.getHeroi().getVida();
        bool jogou = jogarDoCatalogo(partida, catalogo, "T10", Alvo(*aliada));
        verificador.verificar(jogou && aliada->getVida() > 2 && aliada->getVidaMaxima() == aliada->getVida()
                                  && atual.getHeroi().getVida() == vidaFerida + valorDoEfeito(catalogo, "T10", 1),
                              "Colo de Gaia (T10): mais vida na criatura aliada e cura no proprio heroi");
    }
    {
        // Ganimedes: com tudo cheio de vida, o alvo continua obrigatorio (como no Hearthstone)
        Partida partida(catalogo, "Zeus", SEMENTE_CARTAS_NOVAS);
        partida.iniciar();
        partida.iniciarTurno();
        Jogador& atual = partida.jogadorDaVez();
        bool semAlvo = jogarDoCatalogo(partida, catalogo, "D6", Alvo());
        bool comAlvo = partida.jogarCarta(atual.getMao().quantidade() - 1, Alvo(atual.getHeroi()));
        verificador.verificar(!semAlvo && comAlvo && atual.getMesa().quantidade() == 1,
                              "Ganimedes (D6): exige um alvo para a cura, e o proprio heroi serve");
    }
}

// ------------------- PONTO DE ENTRADA DO GRUPO --- //

void testarCartasNovas(Verificador& verificador)
{
    verificador.secao("Deck de 20 (cartas.txt)");
    testarDeckDeVinte(verificador);

    verificador.secao("Cartas da v1.2: texto");
    testarTextosDasCartasNovas(verificador);

    verificador.secao("Cartas da v1.2: efeitos pela Partida");
    testarEfeitosDasCartasNovas(verificador);
}
