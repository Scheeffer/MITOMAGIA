#include "TelaMulligan.h"

#include "Estilo.h"
#include "WidgetCarta.h"

#include "modelo/Heroi.h"
#include "modelo/Jogador.h"
#include "modelo/Partida.h"
#include "modelo/PilhaDeCartas.h"
#include "modelo/Tesouro.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

// ------------------- CONSTANTES --- //

const int LARGURA_CARTA_MULLIGAN = 180;
const int ALTURA_CARTA_MULLIGAN = 270;
const int ESPACO_ENTRE_CARTAS = 24;
const int ESPACO = 20;
const int TAMANHO_TITULO = 30;
const int TAMANHO_CONFRONTO = 18;

// ------------------- CONSTRUTOR --- //

TelaMulligan::TelaMulligan(QWidget* parent)
    : QWidget(parent),
      partida(nullptr),
      cartas(),
      marcadas(),
      linhaCartas(new QHBoxLayout),
      confronto(new QLabel),
      quemComeca(new QLabel)
{
    QLabel* titulo = new QLabel("Mão inicial");
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-weight: bold; font-size: " + QString::number(TAMANHO_TITULO) + "px;");
    confronto->setAlignment(Qt::AlignCenter);
    confronto->setStyleSheet("font-size: " + QString::number(TAMANHO_CONFRONTO) + "px;");
    quemComeca->setAlignment(Qt::AlignCenter);
    QLabel* instrucao = new QLabel("Clique nas cartas que quer trocar (borda amarela) e confirme.");
    instrucao->setAlignment(Qt::AlignCenter);

    linhaCartas->setSpacing(ESPACO_ENTRE_CARTAS);
    linhaCartas->addStretch();
    linhaCartas->addStretch();

    QPushButton* botaoConfirmar = new QPushButton("Confirmar");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addStretch();
    layout->addWidget(titulo);
    layout->addWidget(confronto);
    layout->addWidget(quemComeca);
    layout->addSpacing(ESPACO);
    layout->addLayout(linhaCartas);
    layout->addSpacing(ESPACO);
    layout->addWidget(instrucao);
    layout->addWidget(botaoConfirmar, 0, Qt::AlignHCenter);
    layout->addStretch();

    connect(botaoConfirmar, &QPushButton::clicked, this, &TelaMulligan::confirmarClicado);
}

// ------------------- PARTIDA --- //

void TelaMulligan::mostrar(Partida* novaPartida)
{
    partida = novaPartida;
    if (partida == nullptr) {
        return;
    }
    const Jogador& humano = partida->getHumano();
    const Jogador& ia = partida->getIA();
    prepararWidgets(humano.getMao().quantidade());
    marcadas.assign(humano.getMao().quantidade(), false);

    confronto->setText(QString::fromStdString(humano.getHeroi().getPersonagem()) + " ("
                       + nomeDaClasse(humano.getHeroi().getClasse()) + ")  x  "
                       + QString::fromStdString(ia.getHeroi().getPersonagem()) + " ("
                       + nomeDaClasse(ia.getHeroi().getClasse()) + ")");
    // O bonus de quem joga em segundo ja esta no estoque (Partida::iniciar)
    if (partida->ehVezDoHumano()) {
        quemComeca->setText("Você começa. A IA joga em segundo e recebe "
                            + QString::fromStdString(textoDracmas(ia.getTesouro().getEstoque())) + ".");
    } else {
        quemComeca->setText("A IA começa. Você joga em segundo e recebe "
                            + QString::fromStdString(textoDracmas(humano.getTesouro().getEstoque())) + ".");
    }
    atualizar();
}

/* Os widgets tambem esquecem as cartas, que morrem com a Partida */
void TelaMulligan::desligar()
{
    for (int i = 0; i < static_cast<int>(cartas.size()); i++) {
        cartas[i]->setCarta(nullptr);
    }
    partida = nullptr;
}

// ------------------- SLOTS --- //

/* sender() diz qual WidgetCarta foi clicado; a posicao no vetor e a posicao na mao */
void TelaMulligan::cartaClicada()
{
    for (int i = 0; i < static_cast<int>(cartas.size()) && i < static_cast<int>(marcadas.size()); i++) {
        if (cartas[i] == sender()) {
            marcadas[i] = !marcadas[i];
        }
    }
    atualizar();
}

/* substituir() mantem a posicao das cartas, entao os indices marcados continuam validos */
void TelaMulligan::confirmarClicado()
{
    if (partida == nullptr) {
        return;
    }
    for (int i = 0; i < static_cast<int>(marcadas.size()); i++) {
        if (marcadas[i]) {
            partida->trocarCartasMulligan(partida->getHumano(), i);
        }
    }
    emit mulliganConcluido();
}

// ------------------- AUXILIARES --- //

void TelaMulligan::prepararWidgets(int quantidade)
{
    while (static_cast<int>(cartas.size()) < quantidade) {
        WidgetCarta* widget = new WidgetCarta(nullptr, this);
        widget->setFixedSize(LARGURA_CARTA_MULLIGAN, ALTURA_CARTA_MULLIGAN);
        // Insere antes do ultimo stretch, para as cartas ficarem centralizadas
        linhaCartas->insertWidget(linhaCartas->count() - 1, widget);
        connect(widget, &WidgetCarta::clicada, this, &TelaMulligan::cartaClicada);
        cartas.push_back(widget);
    }
}

void TelaMulligan::atualizar()
{
    if (partida == nullptr) {
        return;
    }
    const PilhaDeCartas& mao = partida->getHumano().getMao();
    for (int i = 0; i < static_cast<int>(cartas.size()); i++) {
        bool existe = i < mao.quantidade();
        cartas[i]->setVisible(existe);
        if (existe) {
            cartas[i]->setCarta(mao.cartaEm(i));
            cartas[i]->setDestaque(marcadas[i] ? DestaqueCarta::Selecionada : DestaqueCarta::Nenhum);
        }
    }
}
