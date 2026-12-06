#include "TelaPartida.h"

#include "BalaoDeFala.h"
#include "BalaoDeValor.h"
#include "Estilo.h"
#include "RotuloClicavel.h"
#include "WidgetCarta.h"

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
#include "persistencia/Opcoes.h"

#include <QBrush>
#include <QCheckBox>
#include <QColor>
#include <QFrame>
#include <QHBoxLayout>
#include <QIcon>
#include <QKeyEvent>
#include <QLabel>
#include <QLayout>
#include <QListWidget>
#include <QList>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPixmap>
#include <QPushButton>
#include <QSize>
#include <QSizePolicy>
#include <QSpinBox>
#include <QStringList>
#include <QTabWidget>
#include <QTimer>
#include <QVBoxLayout>

#include <string>

// ------------------- CONSTANTES --- //

const int LARGURA_CARTA_MAO = 100;
const int ALTURA_CARTA_MAO = 150;
const int LARGURA_CARTA_MESA = 100;
const int ALTURA_CARTA_MESA = 135;
const int LARGURA_VERSO = 34;
const int ALTURA_VERSO = 50;
// Cabe "Vida 20/20   Escudo 15" em Cinzel Black ao lado do retrato de 48 px
const int LARGURA_BOTAO_HEROI = 250;
const int ALTURA_BOTAO_HEROI = 62;
const int LARGURA_BOTAO_PODER = 200;
const int TAMANHO_ICONE_HEROI = 48;
const int LARGURA_PAINEL_LATERAL = 270;
const int MARGEM = 8;
const int MARGEM_QUADRO = 4;
// Margem vertical pequena: os paineis nao aumentam a altura minima da janela (notebook de 1366 x 768)
const int MARGEM_PAINEL = 6;
const int MARGEM_PAINEL_VERTICAL = 2;
const int ESPACO_ENTRE_CARTAS = 6;
const int ESPACO_VERSOS = 3;
const int TAMANHO_ROTULO_TURNO = 16;
const int TAMANHO_TEMPO = 17;
const int LINHAS_DA_MENSAGEM = 2;
const int SEGUNDOS_DE_ALERTA = 10;

const int PASSO_PAUSA_IA = 100;

/* Intervalo entre dois baloes no mesmo alvo (fila) */
const int INTERVALO_FILA_MS = 150;
/* O balao do heroi nasce sobre o retrato: borda + recuo do botao + meio retrato */
const int CENTRO_DO_RETRATO_X = 40;

/* Easter egg do relogio */
const char* const PERSONAGEM_DO_TEMPO = "Cronos";
const char* const FALA_DO_CRONOS = "Ninguém mexe no meu tempo";

const char* const COR_MENSAGEM = "#ffd98a";
const char* const COR_TEMPO_NORMAL = "#f3ead7";
const char* const COR_TEMPO_ALERTA = "#ff5a36";
const char* const COR_LINHA_DE_TURNO = "#c9a13b";
const char* const PREFIXO_LINHA_DE_TURNO = "---";
const char* const ESTILO_DESISTIR = "QPushButton { background-color: #b23a32; color: #fdf8ec; border-color: #7a241f; }"
                                    "QPushButton:hover { background-color: #c9483f; }";

// ------------------- AUXILIARES DO ARQUIVO --- //

/* Painel escuro (Estilo) em volta de um grupo de widgets: o texto claro nao fica sobre o marmore branco.
   Na vertical o painel fica na altura do conteudo; com a janela maior, quem cresce sao as mesas */
QFrame* painelCom(QLayout* conteudo)
{
    QFrame* painel = novoPainel();
    conteudo->setContentsMargins(MARGEM_PAINEL, MARGEM_PAINEL_VERTICAL, MARGEM_PAINEL, MARGEM_PAINEL_VERTICAL);
    painel->setLayout(conteudo);
    painel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    return painel;
}

/* As cartas das duas mesas numa lista so (primeiro a IA, depois o jogador) */
std::vector<WidgetCarta*> juntarMesas(const std::vector<WidgetCarta*>& mesaIA,
                                      const std::vector<WidgetCarta*>& mesaJogador)
{
    std::vector<WidgetCarta*> todas;
    for (int i = 0; i < static_cast<int>(mesaIA.size()); i++) {
        todas.push_back(mesaIA[i]);
    }
    for (int i = 0; i < static_cast<int>(mesaJogador.size()); i++) {
        todas.push_back(mesaJogador[i]);
    }
    return todas;
}

// ------------------- CONSTRUTOR --- //

TelaPartida::TelaPartida(Opcoes& opcoes, QWidget* parent)
    : TelaComFundo(parent),
      partida(nullptr),
      opcoes(opcoes),
      timerTurno(new QTimer(this)),
      timerIA(new QTimer(this)),
      segundosRestantes(SEGUNDOS_POR_TURNO),
      modo(ModoSelecao::Nenhum),
      indiceSelecionado(NENHUM),
      linhasDoLog(0),
      fimAvisado(false),
      botaoHeroiIA(new QPushButton),
      recursosIA(new QLabel),
      fileiraMaoIA(new QHBoxLayout),
      maoIA(),
      fileiraMesaIA(new QHBoxLayout),
      mesaIA(),
      rotuloTurno(new QLabel),
      rotuloTempo(new RotuloClicavel),
      rotuloMensagem(new QLabel),
      botaoEncerrar(new QPushButton("Encerrar turno")),
      fileiraMesaJogador(new QHBoxLayout),
      mesaJogador(),
      botaoHeroiJogador(new QPushButton),
      botaoPoder(new QPushButton),
      recursosJogador(new QLabel),
      fileiraMaoJogador(new QHBoxLayout),
      maoJogador(),
      listaLog(new QListWidget),
      campoPausa(new QSpinBox),
      caixaRelogio(new QCheckBox("Relógio de 60 s por turno")),
      rotuloSemente(new QLabel),
      falaDoCronos(new BalaoDeFala(FALA_DO_CRONOS, this)),
      cartasAntes(),
      posicoesAntes()
{
    setFocusPolicy(Qt::ClickFocus);

    // Log e Opcoes num painel escuro da altura da tela
    QFrame* painelLateral = novoPainel();
    QVBoxLayout* lateral = new QVBoxLayout(painelLateral);
    lateral->setContentsMargins(MARGEM_PAINEL, MARGEM_PAINEL, MARGEM_PAINEL, MARGEM_PAINEL);
    lateral->addWidget(criarPainelLateral());

    QHBoxLayout* raiz = new QHBoxLayout(this);
    raiz->setContentsMargins(MARGEM, MARGEM, MARGEM, MARGEM);
    raiz->addWidget(painelLateral);
    raiz->addWidget(criarCampo(), 1);

    timerTurno->setInterval(UM_SEGUNDO_MS);
    timerIA->setSingleShot(true);

    connect(timerTurno, &QTimer::timeout, this, &TelaPartida::segundoPassou);
    connect(timerIA, &QTimer::timeout, this, &TelaPartida::executarAcaoIA);
    connect(botaoHeroiIA, &QPushButton::clicked, this, &TelaPartida::heroiInimigoClicado);
    connect(botaoHeroiJogador, &QPushButton::clicked, this, &TelaPartida::heroiAliadoClicado);
    connect(botaoPoder, &QPushButton::clicked, this, &TelaPartida::poderClicado);
    connect(botaoEncerrar, &QPushButton::clicked, this, &TelaPartida::encerrarTurnoClicado);
    connect(campoPausa, &QSpinBox::valueChanged, this, &TelaPartida::pausaIAAlterada);
    connect(caixaRelogio, &QCheckBox::toggled, this, &TelaPartida::relogioAlterado);
    connect(rotuloTempo, &RotuloClicavel::clicado, this, &TelaPartida::relogioClicado);
}

// ------------------- CICLO DA PARTIDA --- //

void TelaPartida::comecar(Partida* novaPartida)
{
    partida = novaPartida;
    fimAvisado = false;
    cancelarSelecao();
    mostrarMensagem("");
    listaLog->clear();
    linhasDoLog = 0;
    if (partida == nullptr) {
        return;
    }

    campoPausa->blockSignals(true);
    campoPausa->setValue(opcoes.getPausaIA());
    campoPausa->blockSignals(false);
    caixaRelogio->blockSignals(true);
    caixaRelogio->setChecked(opcoes.getRelogioLigado());
    caixaRelogio->blockSignals(false);
    rotuloSemente->setText("Semente desta partida: " + QString::number(partida->getSemente())
                           + "\nPara repetir: mitomagia --semente " + QString::number(partida->getSemente()));
    definirArteDoHeroi(botaoHeroiIA, partida->getIA().getHeroi());
    definirArteDoHeroi(botaoHeroiJogador, partida->getHumano().getHeroi());

    reiniciarRelogio();
    atualizar();
    if (!verificarFim()) {
        agendarIA();
    }
}

void TelaPartida::desligar()
{
    timerTurno->stop();
    timerIA->stop();
    cancelarSelecao();
    apagarBaloes();
    falaDoCronos->calar();
    cartasAntes.clear();
    posicoesAntes.clear();
    esquecerCartas(maoIA);
    esquecerCartas(mesaIA);
    esquecerCartas(mesaJogador);
    esquecerCartas(maoJogador);
    partida = nullptr;
}

// ------------------- EVENTOS --- //

void TelaPartida::mousePressEvent(QMouseEvent* evento)
{
    if (modo != ModoSelecao::Nenhum) {
        cancelarSelecao();
        mostrarMensagem("");
        atualizar();
    }
    TelaComFundo::mousePressEvent(evento);
}

void TelaPartida::keyPressEvent(QKeyEvent* evento)
{
    if (evento->key() == Qt::Key_Escape && modo != ModoSelecao::Nenhum) {
        cancelarSelecao();
        mostrarMensagem("");
        atualizar();
        return;
    }
    TelaComFundo::keyPressEvent(evento);
}

// ------------------- SLOTS: CLIQUES --- //

void TelaPartida::cartaClicada()
{
    int indice = indiceDoEmissor(maoJogador);
    if (indice != NENHUM) {
        cartaDaMaoClicada(indice);
        return;
    }
    indice = indiceDoEmissor(mesaJogador);
    if (indice != NENHUM) {
        criaturaAliadaClicada(indice);
        return;
    }
    indice = indiceDoEmissor(mesaIA);
    if (indice != NENHUM) {
        criaturaInimigaClicada(indice);
    }
    // Verso da mao da IA: nada a fazer
}

void TelaPartida::heroiAliadoClicado()
{
    if (!humanoPodeAgir()) {
        return;
    }
    guardarPosicoes();
    if (modo == ModoSelecao::Carta || modo == ModoSelecao::Poder) {
        usarAlvo(Alvo(partida->getHumano().getHeroi()));
    }
}

void TelaPartida::heroiInimigoClicado()
{
    if (!humanoPodeAgir()) {
        return;
    }
    guardarPosicoes();
    Heroi& heroi = partida->getIA().getHeroi();
    if (modo == ModoSelecao::Carta || modo == ModoSelecao::Poder) {
        usarAlvo(Alvo(heroi));
    } else if (modo == ModoSelecao::Ataque) {
        QString recusa = partida->getIA().getMesa().temProvocar()
                       ? "Provocar: ataque primeiro uma criatura com Provocar."
                       : "Esta criatura não pode atacar o herói agora.";
        concluirAcao(partida->atacar(indiceSelecionado), recusa);
    } else {
        mostrarMensagem("Para atacar " + QString::fromStdString(heroi.getPersonagem())
                        + ", clique antes em uma criatura sua ou no poder do herói.");
    }
}

void TelaPartida::poderClicado()
{
    if (!humanoPodeAgir()) {
        return;
    }
    if (modo == ModoSelecao::Poder) {
        cancelarSelecao();
        mostrarMensagem("");
        atualizar();
        return;
    }
    cancelarSelecao();
    if (poderTemAlvo()) {
        selecionar(ModoSelecao::Poder, NENHUM,
                   "Escolha o alvo do poder (" + QString::number(partida->getHumano().getHeroi().getDanoPoder())
                       + " de dano). Esc ou botão direito cancela.");
    } else {
        mostrarMensagem("Poder indisponível: já usado neste turno ou faltam Dracmas.");
        atualizar();
    }
}

void TelaPartida::encerrarTurnoClicado()
{
    if (!humanoPodeAgir()) {
        return;
    }
    mostrarMensagem("");
    passarTurno();
}

/* Os timers param enquanto a pergunta esta aberta: a partida nao muda por tras do dialogo */
void TelaPartida::desistirClicado()
{
    if (partida == nullptr || partida->terminou()) {
        return;
    }
    bool iaAgendada = timerIA->isActive();
    timerTurno->stop();
    timerIA->stop();

    // Botoes com texto proprio, em portugues; Esc e o padrao continuam a partida
    QMessageBox pergunta(QMessageBox::Question, "Desistir", "Desistir conta como derrota. Quer mesmo desistir?",
                         QMessageBox::NoButton, this);
    QPushButton* opcaoDesistir = pergunta.addButton("Desistir", QMessageBox::AcceptRole);
    QPushButton* opcaoContinuar = pergunta.addButton("Continuar jogando", QMessageBox::RejectRole);
    pergunta.setDefaultButton(opcaoContinuar);
    pergunta.setEscapeButton(opcaoContinuar);
    pergunta.exec();
    if (pergunta.clickedButton() == opcaoDesistir) {
        cancelarSelecao();
        partida->desistir();
        verificarFim();
        return;
    }
    if (opcoes.getRelogioLigado()) {
        timerTurno->start();
    }
    if (iaAgendada) {
        agendarIA();
    }
}

/* O Opcoes limita a pausa a faixa permitida; o campo mostra o valor ja corrigido */
void TelaPartida::pausaIAAlterada(int milissegundos)
{
    opcoes.setPausaIA(milissegundos);
    if (campoPausa->value() != opcoes.getPausaIA()) {
        campoPausa->blockSignals(true);
        campoPausa->setValue(opcoes.getPausaIA());
        campoPausa->blockSignals(false);
    }
    emit opcoesAlteradas();
}

void TelaPartida::relogioAlterado(bool ligado)
{
    opcoes.setRelogioLigado(ligado);
    emit opcoesAlteradas();
    if (partida == nullptr || partida->terminou()) {
        return;
    }
    reiniciarRelogio();
    atualizarCentro();
}

// ------------------- SLOTS: TIMERS --- //

void TelaPartida::segundoPassou()
{
    if (partida == nullptr || partida->terminou()) {
        timerTurno->stop();
        return;
    }
    segundosRestantes--;
    if (segundosRestantes > 0) {
        atualizarCentro();
        return;
    }
    QString aviso = partida->ehVezDoHumano() ? "Seu tempo acabou: turno encerrado." : "O tempo da IA acabou.";
    passarTurno();
    mostrarMensagem(aviso);
}

/* A tela so conversa com a Partida, que pede a acao a quem esta na vez (polimorfismo, sem dynamic_cast) */
void TelaPartida::executarAcaoIA()
{
    if (partida == nullptr || partida->terminou() || partida->ehVezDoHumano()) {
        return;
    }
    guardarPosicoes();
    bool agiu = partida->executarAcaoAutomatica();
    if (!agiu) {
        passarTurno();
        return;
    }
    atualizar();
    mostrarEventos();
    if (!verificarFim()) {
        agendarIA();
    }
}

/* Clique normal do jogo nunca chega aqui: so o clique no relogio. O clique tambem segue para a
   tela (RotuloClicavel), entao uma selecao em andamento e cancelada como antes */
void TelaPartida::relogioClicado()
{
    if (partida == nullptr || partida->terminou() || !opcoes.getRelogioLigado()) {
        return;
    }
    if (partida->getHumano().getHeroi().getPersonagem() != PERSONAGEM_DO_TEMPO || falaDoCronos->estaFalando()) {
        return;
    }
    // A ponta do balao toca o alto do retrato do Cronos
    falaDoCronos->falarEm(botaoHeroiJogador->mapTo(this, QPoint(CENTRO_DO_RETRATO_X, 0)));
}

// ------------------- CLIQUES NAS CARTAS --- //

/* Sem alvo: joga na hora. Precisa de alvo: espera o segundo clique */
void TelaPartida::cartaDaMaoClicada(int indice)
{
    if (!humanoPodeAgir()) {
        return;
    }
    guardarPosicoes();
    if (modo == ModoSelecao::Carta && indice == indiceSelecionado) {
        cancelarSelecao();
        mostrarMensagem("");
        atualizar();
        return;
    }
    cancelarSelecao();
    const Carta* carta = partida->getHumano().getMao().cartaEm(indice);
    if (carta == nullptr) {
        return;
    }
    QString nome = QString::fromStdString(carta->getNome());

    if (partida->podeJogarCarta(indice, Alvo())) {
        concluirAcao(partida->jogarCarta(indice, Alvo()), "");
    } else if (cartaTemJogada(indice)) {
        selecionar(ModoSelecao::Carta, indice, "Escolha o alvo de " + nome + ". Esc ou botão direito cancela.");
    } else if (carta->getCusto() > partida->getHumano().getTesouro().getEstoque()) {
        mostrarMensagem("Dracmas insuficientes: " + nome + " custa " + QString::number(carta->getCusto()) + ".");
        atualizar();
    } else {
        mostrarMensagem("Não dá para jogar " + nome + " agora: mesa cheia ou nenhum alvo válido.");
        atualizar();
    }
}

void TelaPartida::criaturaAliadaClicada(int indice)
{
    if (!humanoPodeAgir()) {
        return;
    }
    guardarPosicoes();
    Criatura* criatura = partida->getHumano().getMesa().criaturaEm(indice);
    if (criatura == nullptr) {
        return;
    }
    if (modo == ModoSelecao::Carta || modo == ModoSelecao::Poder) {
        usarAlvo(Alvo(*criatura));
        return;
    }
    if (modo == ModoSelecao::Ataque && indice == indiceSelecionado) {
        cancelarSelecao();
        mostrarMensagem("");
        atualizar();
        return;
    }
    QString nome = QString::fromStdString(criatura->getNome());
    if (criaturaTemAtaque(indice)) {
        selecionar(ModoSelecao::Ataque, indice, "Escolha quem " + nome + " vai atacar. Esc ou botão direito cancela.");
        return;
    }
    cancelarSelecao();
    QString estado = estadoDaCriatura(*criatura, true);
    QString motivo = estado.isEmpty() ? QString(".") : " (" + estado + ").";
    mostrarMensagem(nome + " não pode atacar agora" + motivo);
    atualizar();
}

void TelaPartida::criaturaInimigaClicada(int indice)
{
    if (!humanoPodeAgir()) {
        return;
    }
    guardarPosicoes();
    Criatura* criatura = partida->getIA().getMesa().criaturaEm(indice);
    if (criatura == nullptr) {
        return;
    }
    if (modo == ModoSelecao::Carta || modo == ModoSelecao::Poder) {
        usarAlvo(Alvo(*criatura));
    } else if (modo == ModoSelecao::Ataque) {
        QString recusa = partida->getIA().getMesa().temProvocar()
                       ? "Provocar: ataque primeiro uma criatura com Provocar."
                       : "Ataque inválido.";
        concluirAcao(partida->atacar(indiceSelecionado, indice), recusa);
    } else {
        mostrarMensagem("Para atacar, clique antes em uma criatura sua.");
    }
}

void TelaPartida::usarAlvo(const Alvo& alvo)
{
    if (modo == ModoSelecao::Carta) {
        concluirAcao(partida->jogarCarta(indiceSelecionado, alvo), "Alvo inválido para esta carta.");
    } else if (modo == ModoSelecao::Poder) {
        concluirAcao(partida->usarPoder(alvo), "Alvo inválido para o poder.");
    }
}

// ------------------- FLUXO --- //

void TelaPartida::selecionar(ModoSelecao novoModo, int indice, const QString& instrucao)
{
    modo = novoModo;
    indiceSelecionado = indice;
    mostrarMensagem(instrucao);
    atualizar();
}

void TelaPartida::cancelarSelecao()
{
    modo = ModoSelecao::Nenhum;
    indiceSelecionado = NENHUM;
}

/* Acao recusada nao muda nada no modelo; a selecao fica para o jogador tentar outro alvo */
void TelaPartida::concluirAcao(bool aceita, const QString& recusa)
{
    if (aceita) {
        cancelarSelecao();
        mostrarMensagem("");
    } else {
        mostrarMensagem(recusa);
    }
    atualizar();
    if (aceita) {
        mostrarEventos();
    }
    verificarFim();
}

void TelaPartida::passarTurno()
{
    cancelarSelecao();
    timerIA->stop();
    partida->encerrarTurno();
    reiniciarRelogio();
    atualizar();
    if (!verificarFim()) {
        agendarIA();
    }
}

void TelaPartida::agendarIA()
{
    if (partida != nullptr && !partida->terminou() && !partida->ehVezDoHumano()) {
        timerIA->start(opcoes.getPausaIA());
    }
}

void TelaPartida::reiniciarRelogio()
{
    segundosRestantes = SEGUNDOS_POR_TURNO;
    if (opcoes.getRelogioLigado()) {
        timerTurno->start();
    } else {
        timerTurno->stop();
    }
}

bool TelaPartida::verificarFim()
{
    if (partida == nullptr || !partida->terminou()) {
        return false;
    }
    if (!fimAvisado) {
        fimAvisado = true;
        timerTurno->stop();
        timerIA->stop();
        cancelarSelecao();
        atualizar();
        emit partidaTerminada();
    }
    return true;
}

// ------------------- CONSULTAS AO MODELO --- //

bool TelaPartida::humanoPodeAgir() const
{
    return partida != nullptr && !partida->terminou() && partida->ehVezDoHumano();
}

bool TelaPartida::cartaTemJogada(int indiceMao)
{
    if (partida->podeJogarCarta(indiceMao, Alvo())) {
        return true;
    }
    std::vector<Alvo> alvos = alvosEmJogo();
    for (int i = 0; i < static_cast<int>(alvos.size()); i++) {
        if (partida->podeJogarCarta(indiceMao, alvos[i])) {
            return true;
        }
    }
    return false;
}

bool TelaPartida::criaturaTemAtaque(int indiceMesa)
{
    if (partida->podeAtacar(indiceMesa)) {
        return true;
    }
    int inimigas = partida->getIA().getMesa().quantidade();
    for (int i = 0; i < inimigas; i++) {
        if (partida->podeAtacar(indiceMesa, i)) {
            return true;
        }
    }
    return false;
}

bool TelaPartida::poderTemAlvo()
{
    std::vector<Alvo> alvos = alvosEmJogo();
    for (int i = 0; i < static_cast<int>(alvos.size()); i++) {
        if (partida->podeUsarPoder(alvos[i])) {
            return true;
        }
    }
    return false;
}

bool TelaPartida::alvoValidoParaSelecao(const Alvo& alvo)
{
    if (modo == ModoSelecao::Carta) {
        return partida->podeJogarCarta(indiceSelecionado, alvo);
    }
    if (modo == ModoSelecao::Poder) {
        return partida->podeUsarPoder(alvo);
    }
    return false;
}

std::vector<Alvo> TelaPartida::alvosEmJogo()
{
    std::vector<Alvo> alvos;
    alvos.push_back(Alvo(partida->getHumano().getHeroi()));
    alvos.push_back(Alvo(partida->getIA().getHeroi()));
    Mesa& mesaHumano = partida->getHumano().getMesa();
    for (int i = 0; i < mesaHumano.quantidade(); i++) {
        alvos.push_back(Alvo(*mesaHumano.criaturaEm(i)));
    }
    Mesa& mesaInimiga = partida->getIA().getMesa();
    for (int i = 0; i < mesaInimiga.quantidade(); i++) {
        alvos.push_back(Alvo(*mesaInimiga.criaturaEm(i)));
    }
    return alvos;
}

int TelaPartida::indiceDoEmissor(const std::vector<WidgetCarta*>& widgets) const
{
    for (int i = 0; i < static_cast<int>(widgets.size()); i++) {
        if (widgets[i] == sender()) {
            return i;
        }
    }
    return NENHUM;
}

// ------------------- MONTAGEM --- //

/* Abas "Log" (eventos da partida, RF13) e "Opções" (Desistir, RF11; pausa da IA e relogio, RF17) */
QTabWidget* TelaPartida::criarPainelLateral()
{
    listaLog->setWordWrap(true);
    listaLog->setFocusPolicy(Qt::NoFocus);
    listaLog->setSelectionMode(QAbstractItemView::NoSelection);

    campoPausa->setRange(opcoes.getPausaIAMinima(), opcoes.getPausaIAMaxima());
    campoPausa->setSingleStep(PASSO_PAUSA_IA);
    campoPausa->setSuffix(" ms");
    campoPausa->setKeyboardTracking(false);
    rotuloSemente->setWordWrap(true);

    QPushButton* botaoDesistir = new QPushButton("Desistir");
    botaoDesistir->setStyleSheet(ESTILO_DESISTIR);
    connect(botaoDesistir, &QPushButton::clicked, this, &TelaPartida::desistirClicado);

    QLabel* explicacaoPausa = new QLabel("Pausa entre as ações da IA (salva em opcoes.txt)");
    explicacaoPausa->setWordWrap(true);
    QLabel* explicacaoRelogio = new QLabel("Desligado, nenhum turno tem limite de tempo: o seu acaba no botão "
                                           "Encerrar turno, e a IA segue com a pausa acima.");
    explicacaoRelogio->setWordWrap(true);
    QLabel* explicacaoDesistir = new QLabel("Desistir conta como derrota.");
    explicacaoDesistir->setWordWrap(true);

    QWidget* abaOpcoes = new QWidget;
    QVBoxLayout* layoutOpcoes = new QVBoxLayout(abaOpcoes);
    layoutOpcoes->addWidget(explicacaoPausa);
    layoutOpcoes->addWidget(campoPausa);
    layoutOpcoes->addSpacing(MARGEM * 2);
    layoutOpcoes->addWidget(caixaRelogio);
    layoutOpcoes->addWidget(explicacaoRelogio);
    layoutOpcoes->addSpacing(MARGEM * 2);
    layoutOpcoes->addWidget(rotuloSemente);
    layoutOpcoes->addStretch();
    layoutOpcoes->addWidget(explicacaoDesistir);
    layoutOpcoes->addWidget(botaoDesistir);

    QTabWidget* abas = new QTabWidget;
    abas->setFixedWidth(LARGURA_PAINEL_LATERAL);
    abas->addTab(listaLog, "Log");
    abas->addTab(abaOpcoes, "Opções");
    return abas;
}

/* De cima para baixo: IA (heroi e mao virada), mesa da IA, centro, sua mesa, seu heroi, sua mao */
QWidget* TelaPartida::criarCampo()
{
    botaoHeroiIA->setFixedSize(LARGURA_BOTAO_HEROI, ALTURA_BOTAO_HEROI);
    botaoHeroiJogador->setFixedSize(LARGURA_BOTAO_HEROI, ALTURA_BOTAO_HEROI);
    botaoPoder->setFixedSize(LARGURA_BOTAO_PODER, ALTURA_BOTAO_HEROI);
    botaoHeroiIA->setCursor(Qt::PointingHandCursor);
    botaoHeroiJogador->setCursor(Qt::PointingHandCursor);
    botaoHeroiIA->setFocusPolicy(Qt::NoFocus);
    botaoHeroiJogador->setFocusPolicy(Qt::NoFocus);
    botaoPoder->setFocusPolicy(Qt::NoFocus);
    botaoEncerrar->setFocusPolicy(Qt::NoFocus);

    rotuloTurno->setStyleSheet(estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_ROTULO_TURNO));
    rotuloTempo->setStyleSheet(estiloDaFonte(PapelDaFonte::Destaque, TAMANHO_TEMPO));
    rotuloMensagem->setStyleSheet(QString("color: ") + COR_MENSAGEM + ";");
    rotuloMensagem->setWordWrap(true);
    // Altura de duas linhas reservada: o centro nao muda de tamanho quando a mensagem quebra a linha
    rotuloMensagem->setFixedHeight(rotuloMensagem->fontMetrics().lineSpacing() * LINHAS_DA_MENSAGEM);

    fileiraMaoIA->setSpacing(ESPACO_VERSOS);
    fileiraMaoIA->addStretch();
    fileiraMaoIA->addStretch();

    QHBoxLayout* barraIA = new QHBoxLayout;
    barraIA->addWidget(botaoHeroiIA);
    barraIA->addWidget(recursosIA);
    barraIA->addLayout(fileiraMaoIA, 1);

    QHBoxLayout* centro = new QHBoxLayout;
    centro->addWidget(rotuloTurno);
    centro->addSpacing(MARGEM * 2);
    centro->addWidget(rotuloTempo);
    centro->addSpacing(MARGEM * 2);
    centro->addWidget(rotuloMensagem, 1);
    centro->addWidget(botaoEncerrar);

    QHBoxLayout* barraJogador = new QHBoxLayout;
    barraJogador->addWidget(botaoHeroiJogador);
    barraJogador->addWidget(botaoPoder);
    barraJogador->addWidget(recursosJogador);
    barraJogador->addStretch();

    // Paineis escuros nas barras e na mao; as duas mesas ficam sobre o marmore
    QWidget* campo = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(campo);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(painelCom(barraIA));
    layout->addWidget(criarQuadro(fileiraMesaIA, ALTURA_CARTA_MESA, false));
    layout->addWidget(painelCom(centro));
    layout->addWidget(criarQuadro(fileiraMesaJogador, ALTURA_CARTA_MESA, false));
    layout->addWidget(painelCom(barraJogador));
    layout->addWidget(criarQuadro(fileiraMaoJogador, ALTURA_CARTA_MAO, true));
    return campo;
}

QWidget* TelaPartida::criarQuadro(QHBoxLayout* fileira, int alturaMinima, bool comPainel)
{
    QFrame* quadro = comPainel ? novoPainel() : new QFrame;
    if (comPainel) {
        quadro->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    }
    quadro->setMinimumHeight(alturaMinima + 2 * MARGEM_QUADRO);
    fileira->setContentsMargins(MARGEM_QUADRO, MARGEM_QUADRO, MARGEM_QUADRO, MARGEM_QUADRO);
    fileira->setSpacing(ESPACO_ENTRE_CARTAS);
    fileira->addStretch();
    fileira->addStretch();
    quadro->setLayout(fileira);
    return quadro;
}

void TelaPartida::completarFileira(std::vector<WidgetCarta*>& widgets, QHBoxLayout* fileira, int quantidade,
                                   int largura, int altura)
{
    while (static_cast<int>(widgets.size()) < quantidade) {
        WidgetCarta* widget = new WidgetCarta(nullptr, this);
        widget->setFixedSize(largura, altura);
        // Antes do ultimo stretch: as cartas ficam centralizadas na fileira
        fileira->insertWidget(fileira->count() - 1, widget);
        connect(widget, &WidgetCarta::clicada, this, &TelaPartida::cartaClicada);
        widgets.push_back(widget);
    }
    for (int i = 0; i < static_cast<int>(widgets.size()); i++) {
        widgets[i]->setVisible(i < quantidade);
    }
}

void TelaPartida::esquecerCartas(std::vector<WidgetCarta*>& widgets)
{
    for (int i = 0; i < static_cast<int>(widgets.size()); i++) {
        widgets[i]->setCarta(nullptr);
        widgets[i]->setDestaque(DestaqueCarta::Nenhum);
        widgets[i]->setEstado("");
    }
}

// ------------------- DESENHO --- //

void TelaPartida::atualizar()
{
    if (partida == nullptr) {
        return;
    }
    atualizarLadoIA();
    atualizarCentro();
    atualizarLadoJogador();
    atualizarLog();
}

/* A mao da IA aparece virada (RN33): so a quantidade */
void TelaPartida::atualizarLadoIA()
{
    Jogador& ia = partida->getIA();
    bool podeAgir = humanoPodeAgir();

    Alvo alvoHeroi(ia.getHeroi());
    bool heroiEhAlvo = podeAgir && ((modo == ModoSelecao::Ataque && partida->podeAtacar(indiceSelecionado))
                                    || alvoValidoParaSelecao(alvoHeroi));
    atualizarHeroi(botaoHeroiIA, ia.getHeroi(), heroiEhAlvo);
    recursosIA->setText(textoDosRecursos(ia, true));

    completarFileira(maoIA, fileiraMaoIA, ia.getMao().quantidade(), LARGURA_VERSO, ALTURA_VERSO);
    for (int i = 0; i < ia.getMao().quantidade(); i++) {
        maoIA[i]->setCarta(nullptr);
    }

    Mesa& mesa = ia.getMesa();
    completarFileira(mesaIA, fileiraMesaIA, mesa.quantidade(), LARGURA_CARTA_MESA, ALTURA_CARTA_MESA);
    for (int i = 0; i < mesa.quantidade(); i++) {
        Criatura* criatura = mesa.criaturaEm(i);
        bool ehAlvo = podeAgir && ((modo == ModoSelecao::Ataque && partida->podeAtacar(indiceSelecionado, i))
                                   || alvoValidoParaSelecao(Alvo(*criatura)));
        mesaIA[i]->setCarta(criatura);
        mesaIA[i]->setDestaque(ehAlvo ? DestaqueCarta::AlvoValido : DestaqueCarta::Nenhum);
        mesaIA[i]->setEstado(estadoDaCriatura(*criatura, false));
    }
}

void TelaPartida::atualizarCentro()
{
    QString vez = partida->ehVezDoHumano() ? "sua vez" : "vez da IA";
    rotuloTurno->setText("Turno " + QString::number(partida->getTurno()) + " — " + vez);
    bool relogioLigado = opcoes.getRelogioLigado();
    QString cor = relogioLigado && segundosRestantes <= SEGUNDOS_DE_ALERTA ? COR_TEMPO_ALERTA : COR_TEMPO_NORMAL;
    rotuloTempo->setText(relogioLigado ? QString::number(segundosRestantes) + " s" : "sem limite de tempo");
    rotuloTempo->setStyleSheet(estiloDaFonte(PapelDaFonte::Destaque, TAMANHO_TEMPO) + " color: " + cor + ";");
    botaoEncerrar->setEnabled(humanoPodeAgir());
}

void TelaPartida::atualizarLadoJogador()
{
    Jogador& humano = partida->getHumano();
    bool podeAgir = humanoPodeAgir();
    Heroi& heroi = humano.getHeroi();

    atualizarHeroi(botaoHeroiJogador, heroi, podeAgir && alvoValidoParaSelecao(Alvo(heroi)));
    recursosJogador->setText(textoDosRecursos(humano, false));

    if (modo == ModoSelecao::Poder) {
        botaoPoder->setText("Cancelar poder");
    } else if (heroi.foiPoderUsado()) {
        botaoPoder->setText("Poder já usado\nneste turno");
    } else {
        botaoPoder->setText("Poder: " + QString::number(heroi.getDanoPoder()) + " de dano\n(custa "
                            + QString::fromStdString(textoDracmas(heroi.getCustoPoder())) + ")");
    }
    botaoPoder->setEnabled(podeAgir && (modo == ModoSelecao::Poder || poderTemAlvo()));

    Mesa& mesa = humano.getMesa();
    completarFileira(mesaJogador, fileiraMesaJogador, mesa.quantidade(), LARGURA_CARTA_MESA, ALTURA_CARTA_MESA);
    for (int i = 0; i < mesa.quantidade(); i++) {
        Criatura* criatura = mesa.criaturaEm(i);
        DestaqueCarta destaque = DestaqueCarta::Nenhum;
        if (podeAgir) {
            if (modo == ModoSelecao::Ataque && i == indiceSelecionado) {
                destaque = DestaqueCarta::Selecionada;
            } else if (alvoValidoParaSelecao(Alvo(*criatura))) {
                destaque = DestaqueCarta::AlvoValido;
            } else if ((modo == ModoSelecao::Nenhum || modo == ModoSelecao::Ataque) && criaturaTemAtaque(i)) {
                destaque = DestaqueCarta::Disponivel;
            }
        }
        mesaJogador[i]->setCarta(criatura);
        mesaJogador[i]->setDestaque(destaque);
        mesaJogador[i]->setEstado(estadoDaCriatura(*criatura, true));
    }

    PilhaDeCartas& mao = humano.getMao();
    completarFileira(maoJogador, fileiraMaoJogador, mao.quantidade(), LARGURA_CARTA_MAO, ALTURA_CARTA_MAO);
    for (int i = 0; i < mao.quantidade(); i++) {
        DestaqueCarta destaque = DestaqueCarta::Nenhum;
        if (podeAgir) {
            if (modo == ModoSelecao::Carta && i == indiceSelecionado) {
                destaque = DestaqueCarta::Selecionada;
            } else if (cartaTemJogada(i)) {
                destaque = DestaqueCarta::Disponivel;
            }
        }
        maoJogador[i]->setCarta(mao.cartaEm(i));
        maoJogador[i]->setDestaque(destaque);
    }
}

/* Acrescenta so as linhas novas do LogPartida */
void TelaPartida::atualizarLog()
{
    const LogPartida& log = partida->getLog();
    int novas = log.quantidade() - linhasDoLog;
    if (novas <= 0) {
        return;
    }
    std::vector<std::string> linhas = log.ultimas(novas);
    for (int i = 0; i < static_cast<int>(linhas.size()); i++) {
        QListWidgetItem* item = new QListWidgetItem(QString::fromStdString(linhas[i]));
        if (item->text().startsWith(PREFIXO_LINHA_DE_TURNO)) {
            item->setForeground(QBrush(QColor(COR_LINHA_DE_TURNO)));
        }
        listaLog->addItem(item);
    }
    linhasDoLog = log.quantidade();
    listaLog->scrollToBottom();
}

void TelaPartida::atualizarHeroi(QPushButton* botao, const Heroi& heroi, bool alvo)
{
    botao->setText(QString::fromStdString(heroi.getPersonagem()) + " · " + nomeDaClasse(heroi.getClasse())
                   + "\nVida " + QString::number(heroi.getVida()) + "/" + QString::number(heroi.getVidaMaxima())
                   + "   Escudo " + QString::number(heroi.getEscudo()));
    botao->setStyleSheet(estiloDoHeroi(heroi.getClasse(), alvo, PapelDaFonte::Destaque));
}

/* Retrato com a moldura dourada; sem arte no .qrc o botao fica so com a cor da classe (placeholder) */
void TelaPartida::definirArteDoHeroi(QPushButton* botao, const Heroi& heroi)
{
    QPixmap retrato = retratoComMoldura(caminhoArteHeroi(heroi.getPersonagem()), TAMANHO_ICONE_HEROI);
    if (!retrato.isNull()) {
        botao->setIcon(QIcon(retrato));
        botao->setIconSize(QSize(TAMANHO_ICONE_HEROI, TAMANHO_ICONE_HEROI));
    } else {
        botao->setIcon(QIcon());
    }
}

void TelaPartida::mostrarMensagem(const QString& mensagem)
{
    rotuloMensagem->setText(mensagem);
}

/* Renda efetiva; se um modificador a altera, a base aparece entre parenteses (so depois do 1o turno) */
QString TelaPartida::textoDosRecursos(const Jogador& jogador, bool mostrarMao) const
{
    const Tesouro& tesouro = jogador.getTesouro();
    QString renda = QString::number(tesouro.rendaEfetiva());
    // Base 0 so existe antes do primeiro turno do jogador: ali ela ainda nao significa nada
    bool baseTemSentido = tesouro.getRenda() > 0;
    if (baseTemSentido && tesouro.rendaEfetiva() != tesouro.getRenda()) {
        renda += " (base " + QString::number(tesouro.getRenda()) + ")";
    }
    QString texto = "Dracmas " + QString::number(tesouro.getEstoque()) + "   Renda " + renda + "\nDeck "
                  + QString::number(jogador.getDeck().quantidade()) + "   Descarte "
                  + QString::number(jogador.getDescarte().quantidade());
    if (mostrarMao) {
        texto += "   Mão " + QString::number(jogador.getMao().quantidade());
    }
    return texto;
}

/* Explica por que a criatura nao ataca; so faz sentido para o seu lado, na sua vez */
QString TelaPartida::estadoDaCriatura(const Criatura& criatura, bool doJogador) const
{
    QStringList partes;
    if (criatura.estaProtegida()) {
        partes << "Protegida";
    }
    if (doJogador && partida->ehVezDoHumano() && !criatura.podeAtacar()) {
        if (criatura.getJaAtacou()) {
            partes << "Já atacou";
        } else if (criatura.getEntrouNesteTurno() && !criatura.temInvestida()) {
            partes << "Recém-chegada";
        }
    }
    return partes.join(" · ");
}

// ------------------- FUNDO --- //

QString TelaPartida::caminhoDoFundo() const
{
    return CAMINHO_FUNDO_MESA;
}

// ------------------- BALOES --- //

void TelaPartida::guardarPosicoes()
{
    cartasAntes.clear();
    posicoesAntes.clear();
    std::vector<WidgetCarta*> mesas = juntarMesas(mesaIA, mesaJogador);
    for (int i = 0; i < static_cast<int>(mesas.size()); i++) {
        if (mesas[i]->isVisible() && mesas[i]->getCarta() != nullptr) {
            cartasAntes.push_back(mesas[i]->getCarta());
            posicoesAntes.push_back(mesas[i]->mapTo(this, mesas[i]->rect().center()));
        }
    }
}

/* Os eventos vem na ordem em que aconteceram; o atraso so cresce quando o mesmo alvo se repete */
void TelaPartida::mostrarEventos()
{
    std::vector<EventoBatalha> eventos = partida->consumirEventos();
    if (eventos.empty()) {
        return;
    }
    // atualizar() ja trocou as cartas das fileiras: refaz o layout agora para as posicoes valerem
    fileiraMesaIA->activate();
    fileiraMesaJogador->activate();

    for (int i = 0; i < static_cast<int>(eventos.size()); i++) {
        const Alvo& alvo = eventos[i].getAlvo();
        QPoint posicao;
        if (!posicaoDoAlvo(alvo, posicao)) {
            continue;
        }
        int naFila = 0;
        for (int j = 0; j < i; j++) {
            const Alvo& anterior = eventos[j].getAlvo();
            if (anterior.getCriatura() == alvo.getCriatura() && anterior.getHeroi() == alvo.getHeroi()) {
                naFila++;
            }
        }
        // Pai = esta tela: o balao fica por cima de tudo e e apagado junto com ela
        new BalaoDeValor(QString::fromStdString(eventos[i].texto()), corDoEvento(eventos[i].getTipo()), posicao,
                         naFila * INTERVALO_FILA_MS, this);
    }
}

bool TelaPartida::posicaoDoAlvo(const Alvo& alvo, QPoint& posicao) const
{
    if (alvo.ehHeroi()) {
        QPushButton* botao = (alvo.getHeroi() == &partida->getIA().getHeroi()) ? botaoHeroiIA : botaoHeroiJogador;
        posicao = botao->mapTo(this, QPoint(CENTRO_DO_RETRATO_X, botao->height() / 2));
        return true;
    }
    if (!alvo.ehCriatura()) {
        return false;
    }
    const Carta* carta = alvo.getCriatura();
    std::vector<WidgetCarta*> mesas = juntarMesas(mesaIA, mesaJogador);
    for (int i = 0; i < static_cast<int>(mesas.size()); i++) {
        if (mesas[i]->isVisible() && mesas[i]->getCarta() == carta) {
            posicao = mesas[i]->mapTo(this, mesas[i]->rect().center());
            return true;
        }
    }
    // Saiu da mesa (morreu): usa onde ela estava antes da acao
    for (int i = 0; i < static_cast<int>(cartasAntes.size()); i++) {
        if (cartasAntes[i] == carta) {
            posicao = posicoesAntes[i];
            return true;
        }
    }
    return false;
}

void TelaPartida::apagarBaloes()
{
    QList<BalaoDeValor*> baloes = findChildren<BalaoDeValor*>();
    for (int i = 0; i < baloes.size(); i++) {
        delete baloes[i];
    }
}
