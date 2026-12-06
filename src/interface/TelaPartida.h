#ifndef TELAPARTIDA_H
#define TELAPARTIDA_H

#include "TelaComFundo.h"

#include "modelo/Alvo.h"

#include <QPoint>
#include <QString>

#include <vector>

class BalaoDeFala;
class Carta;
class Criatura;
class Heroi;
class Jogador;
class Opcoes;
class Partida;
class QCheckBox;
class QHBoxLayout;
class QKeyEvent;
class QLabel;
class QListWidget;
class QMouseEvent;
class QPushButton;
class QSpinBox;
class QTabWidget;
class QTimer;
class RotuloClicavel;
class WidgetCarta;

// ------------------- MODO DE SELECAO --- //
// Jogar e "clicar na carta e depois no alvo" (secao 7): o primeiro clique
// escolhe o que fazer, o segundo escolhe em quem.

enum class ModoSelecao { Nenhum, Carta, Ataque, Poder };

// ------------------- TELA PARTIDA --- //
// Desenha os herois, as mesas, a mao e o log a partir da Partida e transforma
// cliques em chamadas dos metodos publicos dela. NENHUMA regra fica aqui:
// para destacar jogadas e alvos a tela pergunta a Partida (podeJogarCarta,
// podeAtacar, podeUsarPoder) e, para agir, chama as acoes, que validam de novo.
// Timers: timerTurno conta os 60 s de cada turno (vale tambem para a IA, RN07;
// pode ser desligado na aba Opcoes) e timerIA da a pausa antes de cada acao da
// IA (uma por disparo, DP05).
// Baloes: depois de cada acao aceita (do jogador ou da IA), a tela pede a
// Partida os eventos de batalha e mostra um BalaoDeValor sobre cada alvo.

class TelaPartida : public TelaComFundo
{
    Q_OBJECT

public:
    explicit TelaPartida(Opcoes& opcoes, QWidget* parent = nullptr);

    /* Passa a desenhar a partida (ja com o primeiro turno iniciado) e liga os timers */
    void comecar(Partida* novaPartida);

    /* Para os timers e esquece a partida antes de a JanelaPrincipal fazer delete dela */
    void desligar();

signals:
    /* A partida acabou (vitoria, derrota ou desistencia); emitido uma unica vez */
    void partidaTerminada();

    /* A pausa da IA ou o relogio mudou na aba Opcoes (a JanelaPrincipal grava o arquivo) */
    void opcoesAlteradas();

protected:
    /* Mesa de marmore branco; sem veu (vale o padrao da TelaComFundo) */
    QString caminhoDoFundo() const override;

    /* Clique fora das cartas e dos botoes cancela a selecao */
    void mousePressEvent(QMouseEvent* evento) override;

    /* Esc cancela a selecao */
    void keyPressEvent(QKeyEvent* evento) override;

private slots:
    /* Todas as cartas ligam aqui; sender() diz a zona e a posicao */
    void cartaClicada();
    void heroiAliadoClicado();
    void heroiInimigoClicado();
    void poderClicado();
    void encerrarTurnoClicado();
    void desistirClicado();
    void pausaIAAlterada(int milissegundos);

    /* Liga ou desliga o relogio do turno; ligado, o turno atual ganha 60 s novos */
    void relogioAlterado(bool ligado);

    /* Disparo de 1 s do timerTurno: conta o tempo e encerra o turno no zero */
    void segundoPassou();

    /* Disparo do timerIA: a IA faz UMA acao (ou encerra o turno se nao houver o que fazer) */
    void executarAcaoIA();

    /* Easter egg: clique no relogio com o Cronos como heroi (e o relogio ligado) faz o Cronos falar */
    void relogioClicado();

private:
    const int SEGUNDOS_POR_TURNO = 60;
    const int UM_SEGUNDO_MS = 1000;
    const int NENHUM = -1;

    Partida* partida;
    Opcoes& opcoes;
    QTimer* timerTurno;
    QTimer* timerIA;
    int segundosRestantes;
    ModoSelecao modo;
    int indiceSelecionado;
    int linhasDoLog;
    bool fimAvisado;

    // ------------------- WIDGETS --- //
    // As cartas sao criadas sob demanda e reaproveitadas: a posicao no vetor
    // e a posicao na zona do modelo.

    QPushButton* botaoHeroiIA;
    QLabel* recursosIA;
    QHBoxLayout* fileiraMaoIA;
    std::vector<WidgetCarta*> maoIA;
    QHBoxLayout* fileiraMesaIA;
    std::vector<WidgetCarta*> mesaIA;

    QLabel* rotuloTurno;
    RotuloClicavel* rotuloTempo;
    QLabel* rotuloMensagem;
    QPushButton* botaoEncerrar;

    QHBoxLayout* fileiraMesaJogador;
    std::vector<WidgetCarta*> mesaJogador;
    QPushButton* botaoHeroiJogador;
    QPushButton* botaoPoder;
    QLabel* recursosJogador;
    QHBoxLayout* fileiraMaoJogador;
    std::vector<WidgetCarta*> maoJogador;

    QListWidget* listaLog;
    QSpinBox* campoPausa;
    QCheckBox* caixaRelogio;
    QLabel* rotuloSemente;

    // Fala do Cronos (easter egg): um balao so, reaproveitado; enquanto aparece, outro nao sai
    BalaoDeFala* falaDoCronos;

    // Posicao de cada criatura na tela antes da acao: o balao de quem morreu sai ali
    std::vector<const Carta*> cartasAntes;
    std::vector<QPoint> posicoesAntes;

    // ------------------- MONTAGEM --- //

    QTabWidget* criarPainelLateral();
    QWidget* criarCampo();

    /* Quadro com uma fileira de cartas centralizada; com painel escuro (mao) ou sem (mesas, mostrando o marmore) */
    QWidget* criarQuadro(QHBoxLayout* fileira, int alturaMinima, bool comPainel);

    /* Cria widgets ate a fileira ter 'quantidade' (nunca destroi: os extras so ficam ocultos) */
    void completarFileira(std::vector<WidgetCarta*>& widgets, QHBoxLayout* fileira, int quantidade,
                          int largura, int altura);

    /* Tira a carta de cada widget: nenhum fica apontando para a Partida apagada */
    void esquecerCartas(std::vector<WidgetCarta*>& widgets);

    // ------------------- CLIQUES (CHAMADOS POR cartaClicada) --- //

    void cartaDaMaoClicada(int indice);
    void criaturaAliadaClicada(int indice);
    void criaturaInimigaClicada(int indice);

    /* Segundo clique de Carta ou Poder: joga a carta ou usa o poder no alvo */
    void usarAlvo(const Alvo& alvo);

    // ------------------- FLUXO --- //

    void selecionar(ModoSelecao novoModo, int indice, const QString& instrucao);
    void cancelarSelecao();

    /* Depois de uma acao: limpa a selecao se deu certo, senao explica a recusa */
    void concluirAcao(bool aceita, const QString& recusa);

    void passarTurno();
    void agendarIA();
    /* 60 s novos para o turno; o relogio so corre se estiver ligado nas Opcoes */
    void reiniciarRelogio();

    /* Avisa o fim da partida (uma vez); true se terminou */
    bool verificarFim();

    // ------------------- CONSULTAS AO MODELO --- //

    bool humanoPodeAgir() const;

    /* A carta da mao pode ser jogada sem alvo ou com algum alvo em jogo */
    bool cartaTemJogada(int indiceMao);

    /* A criatura pode atacar o heroi ou alguma criatura inimiga */
    bool criaturaTemAtaque(int indiceMesa);

    bool poderTemAlvo();

    /* O alvo serve para a carta ou o poder selecionado */
    bool alvoValidoParaSelecao(const Alvo& alvo);

    /* Os dois herois e todas as criaturas das duas mesas */
    std::vector<Alvo> alvosEmJogo();

    /* Posicao do widget que emitiu o sinal, ou NENHUM */
    int indiceDoEmissor(const std::vector<WidgetCarta*>& widgets) const;

    // ------------------- DESENHO --- //

    void atualizar();
    void atualizarLadoIA();
    void atualizarCentro();
    void atualizarLadoJogador();
    void atualizarLog();
    void atualizarHeroi(QPushButton* botao, const Heroi& heroi, bool alvo);
    void definirArteDoHeroi(QPushButton* botao, const Heroi& heroi);
    void mostrarMensagem(const QString& mensagem);
    QString textoDosRecursos(const Jogador& jogador, bool mostrarMao) const;
    QString estadoDaCriatura(const Criatura& criatura, bool doJogador) const;

    // ------------------- BALOES --- //

    /* Antes de cada acao: guarda onde esta cada criatura das duas mesas */
    void guardarPosicoes();

    /* Depois de cada acao aceita: um balao por evento, em fila (0,15 s) quando o alvo se repete */
    void mostrarEventos();

    /* Centro do alvo na tela; a criatura que saiu da mesa usa a posicao guardada. false se nao achar */
    bool posicaoDoAlvo(const Alvo& alvo, QPoint& posicao) const;

    /* Apaga os baloes que ainda estiverem na tela */
    void apagarBaloes();
};

#endif // TELAPARTIDA_H
