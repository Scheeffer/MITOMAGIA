#ifndef PARTIDA_H
#define PARTIDA_H

#include "Enumeracoes.h"
#include "EventoBatalha.h"
#include "GeradorAleatorio.h"
#include "LogPartida.h"

#include <string>
#include <vector>

class Alvo;
class Atributos;
class Catalogo;
class Criatura;
class Jogador;

// ------------------- PARTIDA --- //
// Controla os turnos, aplica as regras e decide o fim. E a unica porta de
// entrada das acoes: a interface (cliques) e a IA chamam os mesmos metodos
// publicos, e cada um recusa (false) a acao que a regra nao permite.
// Composicao: cria o JogadorHumano e o JogadorIA com new e os destroi no destrutor.
// Guarda por valor (composicao) os eventos de batalha de cada acao, que a tela
// consome para mostrar os baloes.

class Partida
{
public:
    // ------------------- CICLO DE VIDA --- //

    /* Semente sorteada: cada partida e diferente */
    Partida(Catalogo& catalogo, const std::string& personagem);

    /* Semente fixa: a partida pode ser reproduzida (RNF08; sobrecarga de construtor) */
    Partida(Catalogo& catalogo, const std::string& personagem, int semente);

    /* Destroi os dois jogadores (e, com eles, todas as cartas) */
    ~Partida();

    // ------------------- PREPARACAO --- //

    /* Embaralha, distribui 3 cartas, sorteia quem comeca e da o bonus ao segundo (RN03, RN04) */
    void iniciar();

    /* Troca uma carta da mao inicial por outra do deck; so antes do primeiro turno */
    void trocarCartasMulligan(Jogador& jogador, int indice);

    // ------------------- TURNO --- //

    /* Renda, libera poder e ataques e compra 1 carta para quem esta na vez (RN05) */
    void iniciarTurno();

    /* Passa a vez e ja inicia o turno do outro jogador */
    void encerrarTurno();

    /* So o jogador pode desistir; conta como derrota (RN09) */
    void desistir();

    // ------------------- ACOES DE QUEM ESTA NA VEZ --- //

    /* Paga o custo, tira da mao e joga a carta; false se a regra nao permitir */
    bool jogarCarta(int indiceMao, const Alvo& alvo);

    /* Criatura ataca criatura inimiga (dano mutuo) */
    bool atacar(int atacante, int defensor);

    /* Criatura ataca o heroi inimigo (sobrecarga) */
    bool atacar(int atacante);

    /* Poder do heroi: 1 vez por turno, pagando o custo (RN16) */
    bool usarPoder(const Alvo& alvo);

    /* Compra 1 carta para o jogador e registra no log (inicio do turno e efeitos) */
    void comprarCarta(Jogador& jogador);

    /* Pede a quem esta na vez a proxima acao automatica (a IA); false se nao houver nenhuma */
    bool executarAcaoAutomatica();

    // ------------------- MUDANCAS DE VIDA, ESCUDO E BONUS --- //
    // O unico caminho para mudar vida, escudo, bonus e Protecao durante a partida:
    // cada metodo aplica a mudanca e registra o evento de batalha. Sao usados
    // pelas acoes acima e pelos efeitos das cartas (Efeito::aplicar).

    /* Dano no alvo; o autor soma o dano efetivo so se o alvo for do adversario. Devolve o dano efetivo */
    int causarDano(Jogador& autor, const Alvo& alvo, int dano);

    /* Cura limitada pela vida maxima; devolve a vida recuperada de fato */
    int curar(const Alvo& alvo, int quantidade);

    /* Buff permanente na criatura (DP10) */
    void aplicarBuff(Criatura& criatura, const Atributos& bonus);

    /* Eventos desde a ultima chamada, na ordem em que aconteceram; esvazia a lista.
       A tela chama depois de cada acao. Acao recusada nao gera evento */
    std::vector<EventoBatalha> consumirEventos();

    // ------------------- CONSULTA DAS ACOES (SEM ALTERAR NADA) --- //
    // As acoes acima usam estas consultas antes de agir; a interface as usa para
    // destacar as jogadas e os alvos validos sem repetir nenhuma regra.

    bool podeJogarCarta(int indiceMao, const Alvo& alvo) const;
    bool podeAtacar(int atacante, int defensor) const;
    bool podeAtacar(int atacante) const;
    bool podeUsarPoder(const Alvo& alvo) const;

    // ------------------- CONSULTA --- //

    Jogador& getHumano();
    const Jogador& getHumano() const;
    Jogador& getIA();
    const Jogador& getIA() const;
    Jogador& jogadorDaVez();
    const Jogador& jogadorDaVez() const;

    /* O outro jogador (sobrecarga por const) */
    Jogador& adversarioDe(const Jogador& jogador);
    const Jogador& adversarioDe(const Jogador& jogador) const;

    /* true se o alvo e um dos dois herois ou uma criatura em uma das mesas */
    bool alvoEstaEmJogo(const Alvo& alvo) const;

    bool ehVezDoHumano() const;
    bool terminou() const;
    int getTurno() const;
    ResultadoPartida getResultado() const;
    int getSemente() const;
    LogPartida& getLog();
    const LogPartida& getLog() const;

private:
    /* Nao copiavel: duas copias fariam delete dos mesmos jogadores (declarados e nao implementados) */
    Partida(const Partida& outra);
    Partida& operator=(const Partida& outra);

    const int CARTAS_INICIAIS = 3;
    const int BONUS_SEGUNDO_MINIMO = 1;
    const int BONUS_SEGUNDO_MAXIMO = 2;
    const int INDICE_HUMANO = 0;
    const int INDICE_IA = 1;

    Jogador* humano;
    Jogador* ia;
    int daVez;
    int turno;
    ResultadoPartida resultado;
    LogPartida log;
    GeradorAleatorio gerador;
    Catalogo& catalogo;
    std::vector<EventoBatalha> eventos;

    // ------------------- AUXILIARES --- //

    /* Cria os dois jogadores com os herois e monta os decks pelo catalogo */
    void criarJogadores(const std::string& personagem);

    /* Tira da mesa as criaturas com vida 0 e dispara "Ao morrer" (RN27) */
    void resolverMortes();

    /* Resolve as mortes de um lado; true se alguma criatura morreu */
    bool resolverMortesDe(Jogador& jogador);

    /* "Nome (dono)" para o log: deixa claro de que lado e cada criatura */
    std::string nomeComDono(const Criatura& criatura, const Jogador& dono) const;

    /* Termina a partida se algum heroi estiver sem vida (RN08) */
    void verificarFim();

    /* Registra o que o golpe tirou do alvo, comparando com o estado lido antes:
       Protecao perdida; ou escudo e depois vida (dois eventos, nessa ordem) */
    void registrarDano(const Alvo& alvo, int vidaAntes, int escudoAntes, bool protegidoAntes);

    /* true se o alvo e o heroi ou uma criatura na mesa do jogador */
    bool pertenceA(const Alvo& alvo, const Jogador& jogador) const;
};

#endif // PARTIDA_H
