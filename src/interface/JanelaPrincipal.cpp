#include "JanelaPrincipal.h"

#include "Estilo.h"
#include "TelaHistorico.h"
#include "TelaMenu.h"
#include "TelaMulligan.h"
#include "TelaPartida.h"
#include "TelaRegras.h"
#include "TelaResultado.h"
#include "TelaSelecaoHeroi.h"

#include "modelo/Heroi.h"
#include "modelo/Jogador.h"
#include "modelo/Partida.h"
#include "persistencia/RegistroPartida.h"

#include <QDateTime>
#include <QDir>
#include <QMessageBox>
#include <QStackedWidget>

#include <string>

// ------------------- CONSTANTES --- //
// Caminhos relativos a pasta do executavel (o main.cpp faz dela a pasta atual).

const char* const ARQUIVO_CARTAS = "dados/cartas.txt";
const char* const ARQUIVO_HEROIS = "dados/herois.txt";
const char* const ARQUIVO_HISTORICO = "historico.txt";
const char* const ARQUIVO_OPCOES = "opcoes.txt";
const char* const FORMATO_DATA = "dd/MM/yyyy HH:mm";
const char* const TITULO_JANELA = "MITOMAGIA";

// ------------------- CICLO DE VIDA --- //

/* historico.txt e opcoes.txt podem nao existir na primeira execucao: valem os padroes */
JanelaPrincipal::JanelaPrincipal(int semente, QWidget* parent)
    : QMainWindow(parent),
      catalogo(),
      historico(),
      opcoes(),
      partida(nullptr),
      semente(semente),
      carregou(false),
      avisouSemGravacao(false),
      telas(new QStackedWidget(this)),
      telaMenu(nullptr),
      telaSelecaoHeroi(nullptr),
      telaMulligan(nullptr),
      telaPartida(nullptr),
      telaResultado(nullptr),
      telaHistorico(nullptr),
      telaRegras(nullptr)
{
    carregou = catalogo.carregar(ARQUIVO_CARTAS, ARQUIVO_HEROIS) && catalogo.quantidadeHerois() > 0
            && catalogo.quantidadeModelos() > 0;
    historico.carregar(ARQUIVO_HISTORICO);
    opcoes.carregar(ARQUIVO_OPCOES);

    setWindowTitle(TITULO_JANELA);
    resize(LARGURA_JANELA, ALTURA_JANELA);
    setStyleSheet(folhaDeEstilo());
    setCentralWidget(telas);
    criarTelas();
    mostrarMenu();
}

JanelaPrincipal::~JanelaPrincipal()
{
    liberarPartida();
}

bool JanelaPrincipal::dadosCarregados() const
{
    return carregou;
}

/* O historico.txt serve de teste para a pasta toda: o opcoes.txt fica ao lado dele */
void JanelaPrincipal::conferirGravacao()
{
    if (!historico.podeGravar(ARQUIVO_HISTORICO)) {
        avisarSemGravacao();
    }
}

// ------------------- NAVEGACAO --- //

void JanelaPrincipal::mostrarMenu()
{
    telas->setCurrentWidget(telaMenu);
}

void JanelaPrincipal::mostrarSelecaoHeroi()
{
    telas->setCurrentWidget(telaSelecaoHeroi);
}

void JanelaPrincipal::mostrarRegras()
{
    telas->setCurrentWidget(telaRegras);
}

void JanelaPrincipal::mostrarHistorico()
{
    telaHistorico->atualizar();
    telas->setCurrentWidget(telaHistorico);
}

// ------------------- PARTIDA --- //

/* Sobrecarga de construtor da Partida: semente sorteada ou fixa (RNF08) */
void JanelaPrincipal::comecarPartida(const QString& personagem)
{
    liberarPartida();
    std::string nome = personagem.toStdString();
    if (semente == SEM_SEMENTE) {
        partida = new Partida(catalogo, nome);
    } else {
        partida = new Partida(catalogo, nome, semente);
    }
    partida->iniciar();
    telaMulligan->mostrar(partida);
    telas->setCurrentWidget(telaMulligan);
}

void JanelaPrincipal::comecarTurnos()
{
    if (partida == nullptr) {
        return;
    }
    partida->iniciarTurno();
    telaPartida->comecar(partida);
    telas->setCurrentWidget(telaPartida);
    telaPartida->setFocus();
}

void JanelaPrincipal::terminarPartida()
{
    if (partida == nullptr) {
        return;
    }
    registrarNoHistorico();
    telaResultado->mostrar(partida);
    telas->setCurrentWidget(telaResultado);
}

void JanelaPrincipal::voltarAoMenu()
{
    liberarPartida();
    mostrarMenu();
}

void JanelaPrincipal::salvarOpcoes()
{
    if (!opcoes.salvar(ARQUIVO_OPCOES)) {
        avisarSemGravacao();
    }
}

// ------------------- AUXILIARES --- //

void JanelaPrincipal::criarTelas()
{
    telaMenu = new TelaMenu;
    telaSelecaoHeroi = new TelaSelecaoHeroi(catalogo);
    telaMulligan = new TelaMulligan;
    telaPartida = new TelaPartida(opcoes);
    telaResultado = new TelaResultado;
    telaHistorico = new TelaHistorico(historico, catalogo);
    telaRegras = new TelaRegras(catalogo);

    // addWidget passa a posse de cada tela para o QStackedWidget
    telas->addWidget(telaMenu);
    telas->addWidget(telaSelecaoHeroi);
    telas->addWidget(telaMulligan);
    telas->addWidget(telaPartida);
    telas->addWidget(telaResultado);
    telas->addWidget(telaHistorico);
    telas->addWidget(telaRegras);

    connect(telaMenu, &TelaMenu::jogarPedido, this, &JanelaPrincipal::mostrarSelecaoHeroi);
    connect(telaMenu, &TelaMenu::regrasPedido, this, &JanelaPrincipal::mostrarRegras);
    connect(telaMenu, &TelaMenu::historicoPedido, this, &JanelaPrincipal::mostrarHistorico);
    connect(telaMenu, &TelaMenu::sairPedido, this, &JanelaPrincipal::close);
    connect(telaSelecaoHeroi, &TelaSelecaoHeroi::heroiEscolhido, this, &JanelaPrincipal::comecarPartida);
    connect(telaSelecaoHeroi, &TelaSelecaoHeroi::voltarPedido, this, &JanelaPrincipal::mostrarMenu);
    connect(telaMulligan, &TelaMulligan::mulliganConcluido, this, &JanelaPrincipal::comecarTurnos);
    connect(telaPartida, &TelaPartida::partidaTerminada, this, &JanelaPrincipal::terminarPartida);
    connect(telaPartida, &TelaPartida::opcoesAlteradas, this, &JanelaPrincipal::salvarOpcoes);
    connect(telaResultado, &TelaResultado::voltarAoMenuPedido, this, &JanelaPrincipal::voltarAoMenu);
    connect(telaHistorico, &TelaHistorico::voltarPedido, this, &JanelaPrincipal::mostrarMenu);
    connect(telaRegras, &TelaRegras::voltarPedido, this, &JanelaPrincipal::mostrarMenu);
}

/* Uma linha de historico.txt por partida terminada (RF15) */
void JanelaPrincipal::registrarNoHistorico()
{
    const Heroi& heroiJogador = partida->getHumano().getHeroi();
    const Heroi& heroiIA = partida->getIA().getHeroi();
    std::string data = QDateTime::currentDateTime().toString(FORMATO_DATA).toStdString();
    RegistroPartida registro(data, heroiJogador.getPersonagem(), heroiJogador.getClasse(),
                             heroiIA.getPersonagem(), partida->getResultado(), partida->getTurno());
    historico.registrar(registro);
    if (!historico.salvar(ARQUIVO_HISTORICO)) {
        avisarSemGravacao();
    }
}

/* Ex.: pasta extraida em "Arquivos de Programas" ou pendrive protegido. A marca muda
   antes do dialogo: enquanto ele esta aberto, outra falha nao abre um segundo */
void JanelaPrincipal::avisarSemGravacao()
{
    if (avisouSemGravacao) {
        return;
    }
    avisouSemGravacao = true;
    QString pasta = QDir::toNativeSeparators(QDir::currentPath());
    QMessageBox::warning(this, TITULO_JANELA,
                         "O jogo não consegue gravar nesta pasta:\n" + pasta
                             + "\n\nVocê pode jogar, mas o histórico de partidas e as opções não serão salvos."
                               "\n\nPara salvar, feche o jogo e mova a pasta dele para um lugar seu, "
                               "como Documentos ou a Área de Trabalho.");
}

/* As telas esquecem o ponteiro antes do delete: nenhuma fica apontando para memoria liberada */
void JanelaPrincipal::liberarPartida()
{
    if (telaMulligan != nullptr) {
        telaMulligan->desligar();
    }
    if (telaPartida != nullptr) {
        telaPartida->desligar();
    }
    if (telaResultado != nullptr) {
        telaResultado->desligar();
    }
    delete partida;
    partida = nullptr;
}
