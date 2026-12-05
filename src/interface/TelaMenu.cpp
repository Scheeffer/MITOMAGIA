#include "TelaMenu.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

// ------------------- CONSTANTES --- //

const int TAMANHO_TITULO = 64;
const int TAMANHO_SUBTITULO = 16;
const int LARGURA_BOTAO = 260;
const int ALTURA_BOTAO = 48;
const int ESPACO_ENTRE_BOTOES = 14;
const int ESPACO_ANTES_DOS_BOTOES = 40;

// ------------------- CONSTRUTOR --- //

TelaMenu::TelaMenu(QWidget* parent)
    : QWidget(parent)
{
    QLabel* titulo = new QLabel("MITOMAGIA");
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("color: #c9a13b; font-weight: bold; font-size: " + QString::number(TAMANHO_TITULO)
                          + "px;");

    QLabel* subtitulo = new QLabel("Deuses, semideuses e titãs. E parece que ninguém leu o manual.");
    subtitulo->setAlignment(Qt::AlignCenter);
    subtitulo->setStyleSheet("font-style: italic; font-size: " + QString::number(TAMANHO_SUBTITULO) + "px;");

    QPushButton* botaoJogar = new QPushButton("Jogar");
    QPushButton* botaoRegras = new QPushButton("Regras");
    QPushButton* botaoHistorico = new QPushButton("Histórico");
    QPushButton* botaoSair = new QPushButton("Sair");
    botaoJogar->setFixedSize(LARGURA_BOTAO, ALTURA_BOTAO);
    botaoRegras->setFixedSize(LARGURA_BOTAO, ALTURA_BOTAO);
    botaoHistorico->setFixedSize(LARGURA_BOTAO, ALTURA_BOTAO);
    botaoSair->setFixedSize(LARGURA_BOTAO, ALTURA_BOTAO);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addStretch();
    layout->addWidget(titulo);
    layout->addWidget(subtitulo);
    layout->addSpacing(ESPACO_ANTES_DOS_BOTOES);
    layout->addWidget(botaoJogar, 0, Qt::AlignHCenter);
    layout->addSpacing(ESPACO_ENTRE_BOTOES);
    layout->addWidget(botaoRegras, 0, Qt::AlignHCenter);
    layout->addSpacing(ESPACO_ENTRE_BOTOES);
    layout->addWidget(botaoHistorico, 0, Qt::AlignHCenter);
    layout->addSpacing(ESPACO_ENTRE_BOTOES);
    layout->addWidget(botaoSair, 0, Qt::AlignHCenter);
    layout->addStretch();

    // Sinal ligado a sinal: o clique vira o pedido da tela
    connect(botaoJogar, &QPushButton::clicked, this, &TelaMenu::jogarPedido);
    connect(botaoRegras, &QPushButton::clicked, this, &TelaMenu::regrasPedido);
    connect(botaoHistorico, &QPushButton::clicked, this, &TelaMenu::historicoPedido);
    connect(botaoSair, &QPushButton::clicked, this, &TelaMenu::sairPedido);
}
