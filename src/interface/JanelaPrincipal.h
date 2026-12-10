#ifndef JANELAPRINCIPAL_H
#define JANELAPRINCIPAL_H

#include "persistencia/Catalogo.h"
#include "persistencia/Historico.h"
#include "persistencia/Opcoes.h"

#include <QMainWindow>
#include <QString>

class Partida;
class QStackedWidget;
class TelaHistorico;
class TelaMenu;
class TelaMulligan;
class TelaPartida;
class TelaRegras;
class TelaResultado;
class TelaSelecaoHeroi;

// ------------------- CONSTANTES --- //

/* Sem "--semente N" na linha de comando: cada partida sorteia a sua */
const int SEM_SEMENTE = -1;

// ------------------- JANELA PRINCIPAL --- //
// Conduz o fluxo das telas (secao 7): Menu -> Heroi -> Mulligan -> Partida ->
// Resultado -> Menu, Menu -> Regras e Menu -> Historico.
// Dona (composicao) do Catalogo, do Historico e das Opcoes, e da Partida atual:
// new ao comecar, delete ao voltar ao menu. As telas so guardam ponteiros para
// a Partida, por isso sao desligadas antes do delete.
// As telas em si pertencem ao QStackedWidget pela posse por parent do Qt.

class JanelaPrincipal : public QMainWindow
{
    Q_OBJECT

public:
    /* Le cartas, herois, historico e opcoes e monta as telas */
    explicit JanelaPrincipal(int semente = SEM_SEMENTE, QWidget* parent = nullptr);

    /* Libera a partida em andamento, se houver */
    ~JanelaPrincipal() override;

    /* false se cartas.txt ou herois.txt nao puderam ser lidos (o jogo nao abre) */
    bool dadosCarregados() const;

    /* Ao abrir o jogo: avisa se a pasta nao permite gravar, antes de qualquer partida se perder */
    void conferirGravacao();

private slots:
    void mostrarMenu();
    void mostrarSelecaoHeroi();
    void mostrarRegras();
    void mostrarHistorico();

    /* Cria a Partida com o heroi escolhido e vai para o mulligan */
    void comecarPartida(const QString& personagem);

    /* Depois do mulligan: primeiro turno e tela da partida */
    void comecarTurnos();

    /* Grava no historico e mostra o resultado */
    void terminarPartida();

    /* Do resultado para o menu: a partida e destruida aqui */
    void voltarAoMenu();

    void salvarOpcoes();

private:
    const int LARGURA_JANELA = 1366;
    const int ALTURA_JANELA = 768;

    Catalogo catalogo;
    Historico historico;
    Opcoes opcoes;
    Partida* partida;
    int semente;
    bool carregou;
    bool avisouSemGravacao;

    QStackedWidget* telas;
    TelaMenu* telaMenu;
    TelaSelecaoHeroi* telaSelecaoHeroi;
    TelaMulligan* telaMulligan;
    TelaPartida* telaPartida;
    TelaResultado* telaResultado;
    TelaHistorico* telaHistorico;
    TelaRegras* telaRegras;

    void criarTelas();
    void registrarNoHistorico();

    /* Explica que o historico e as opcoes nao serao salvos; aparece uma vez por execucao */
    void avisarSemGravacao();

    /* Desliga as telas da partida e faz delete dela */
    void liberarPartida();
};

#endif // JANELAPRINCIPAL_H
