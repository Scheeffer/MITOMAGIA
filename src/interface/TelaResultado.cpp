#include "TelaResultado.h"

#include "Estilo.h"

#include "modelo/Heroi.h"
#include "modelo/Jogador.h"
#include "modelo/Partida.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

// ------------------- CONSTANTES --- //

const int TAMANHO_TITULO = 72;
const int TAMANHO_CONFRONTO = 22;
const int TAMANHO_RESUMO = 17;
const int ESPACO = 24;
const char* const COR_VITORIA = "#ffd400";
const char* const COR_DERROTA = "#e0524a";

// ------------------- AUXILIARES DO ARQUIVO --- //

/* "Zeus (Deus)" */
QString descricaoDoHeroi(const Heroi& heroi)
{
    return QString::fromStdString(heroi.getPersonagem()) + " (" + nomeDaClasse(heroi.getClasse()) + ")";
}

// ------------------- CONSTRUTOR --- //

TelaResultado::TelaResultado(QWidget* parent)
    : QWidget(parent),
      partida(nullptr),
      titulo(new QLabel),
      confronto(new QLabel),
      resumo(new QLabel)
{
    titulo->setAlignment(Qt::AlignCenter);
    confronto->setAlignment(Qt::AlignCenter);
    confronto->setStyleSheet("font-size: " + QString::number(TAMANHO_CONFRONTO) + "px;");
    resumo->setAlignment(Qt::AlignCenter);
    resumo->setStyleSheet("font-size: " + QString::number(TAMANHO_RESUMO) + "px;");

    QPushButton* botaoVoltar = new QPushButton("Voltar ao menu");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addStretch();
    layout->addWidget(titulo);
    layout->addWidget(confronto);
    layout->addSpacing(ESPACO);
    layout->addWidget(resumo);
    layout->addSpacing(ESPACO);
    layout->addWidget(botaoVoltar, 0, Qt::AlignHCenter);
    layout->addStretch();

    connect(botaoVoltar, &QPushButton::clicked, this, &TelaResultado::voltarAoMenuPedido);
}

// ------------------- PARTIDA --- //

void TelaResultado::mostrar(Partida* novaPartida)
{
    partida = novaPartida;
    if (partida == nullptr) {
        return;
    }
    const Jogador& humano = partida->getHumano();
    const Jogador& ia = partida->getIA();
    bool venceu = partida->getResultado() == ResultadoPartida::Vitoria;

    titulo->setText(venceu ? "Vitória!" : "Derrota!");
    titulo->setStyleSheet("font-weight: bold; font-size: " + QString::number(TAMANHO_TITULO) + "px; color: "
                          + (venceu ? COR_VITORIA : COR_DERROTA) + ";");
    confronto->setText(descricaoDoHeroi(humano.getHeroi()) + "  x  " + descricaoDoHeroi(ia.getHeroi()));
    resumo->setText("Turnos: " + QString::number(partida->getTurno())
                    + "\nDano causado: você " + QString::number(humano.getDanoCausado()) + " · IA "
                    + QString::number(ia.getDanoCausado())
                    + "\nCartas jogadas: você " + QString::number(humano.getCartasJogadas()) + " · IA "
                    + QString::number(ia.getCartasJogadas())
                    + "\n\nSemente: " + QString::number(partida->getSemente())
                    + " (rode com --semente " + QString::number(partida->getSemente()) + " para repetir)");
}

void TelaResultado::desligar()
{
    partida = nullptr;
}
