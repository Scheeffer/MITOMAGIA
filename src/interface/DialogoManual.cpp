#include "DialogoManual.h"

#include "Estilo.h"

#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

// ------------------- CONSTANTES --- //

const char* const TITULO_JANELA = "O Manual";
const int LARGURA = 580;
const int MARGEM = 28;
const int ESPACO = 14;
const int TAMANHO_TITULO = 30;
const int TAMANHO_SUBTITULO = 14;
const int TAMANHO_TEXTO = 14;
const int TAMANHO_VERSICULO = 15;

const char* const COR_PERGAMINHO = "#f1e2bf";
const char* const COR_TINTA = "#3b2716";
const char* const COR_TITULO = "#6b3f1d";
const char* const COR_LINHA = "#b08d57";

// ------------------- TEXTOS --- //

const char* const SUBTITULO = "Regras oficiais do Olimpo, em vigor desde que ninguém as leu";

const char* const REGRAS =
    "<ol>"
    "<li>Leia este manual antes de jogar. Ninguém leu, mas fica bonito escrever.</li>"
    "<li>O escudo apanha primeiro. A vida só fica sabendo depois, por fofoca.</li>"
    "<li>Dracmas não dão em oliveira. Já tentaram. A oliveira não gostou.</li>"
    "<li>Criatura recém-chegada não ataca: ainda está procurando o crachá.</li>"
    "<li>Provocar é provocar. Reclamações ao Olimpo serão arquivadas, sem ser lidas, como este manual.</li>"
    "<li>O relógio de 60 s é de Cronos. Ele não empresta, não negocia e não aceita \"só mais um minutinho\".</li>"
    "<li>Em caso de dúvida, a culpa é do Hermes: ele entregou as regras no endereço errado.</li>"
    "</ol>";

const char* const CREDITOS =
    "<b>Créditos</b><br>"
    "Henzo Gabriel Scheeffer<br>"
    "PRG203405 — Programação Orientada a Objetos<br>"
    "CST em Eletrônica Industrial, IFSC — Câmpus Florianópolis<br>"
    "2026";

// Texto conferido pelo autor na NVI que ele usa: manter exatamente assim
const char* const VERSICULO =
    "Depois, ouvi todas as criaturas existentes no céu, na terra, debaixo da terra e no mar, e tudo o que "
    "neles há, que diziam: “Ao que está assentado no trono e ao Cordeiro sejam o louvor, a honra, a glória "
    "e o poder, pelos séculos dos séculos!”.";
const char* const REFERENCIA = "Apocalipse 5:13 (NVI)";

// ------------------- AUXILIARES DO ARQUIVO --- //

/* Linha fina cor de tinta desbotada entre as partes do manual */
QFrame* novaLinhaDoManual()
{
    QFrame* linha = new QFrame;
    linha->setFrameShape(QFrame::HLine);
    linha->setStyleSheet(QString("color: ") + COR_LINHA + "; background-color: " + COR_LINHA + ";");
    linha->setFixedHeight(1);
    return linha;
}

/* Rotulo centralizado que quebra a linha */
QLabel* novoTextoDoManual(const QString& texto, const QString& estilo)
{
    QLabel* rotulo = new QLabel(texto);
    rotulo->setWordWrap(true);
    rotulo->setAlignment(Qt::AlignCenter);
    rotulo->setStyleSheet(estilo);
    return rotulo;
}

// ------------------- CONSTRUTOR --- //

DialogoManual::DialogoManual(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(TITULO_JANELA);
    setFixedWidth(LARGURA);
    // A folha de estilo do proprio dialogo vence a da janela: pergaminho e tinta marrom
    setStyleSheet(QString("DialogoManual { background-color: ") + COR_PERGAMINHO + "; } QLabel { color: "
                  + COR_TINTA + "; }");

    QLabel* titulo = novoTextoDoManual(TITULO_JANELA, QString("color: ") + COR_TITULO + "; "
                                                          + estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_TITULO));
    QLabel* subtitulo = novoTextoDoManual(SUBTITULO, estiloDaFonte(PapelDaFonte::Subtitulo, TAMANHO_SUBTITULO));

    QLabel* regras = new QLabel(REGRAS);
    regras->setTextFormat(Qt::RichText);
    regras->setWordWrap(true);
    regras->setStyleSheet(estiloDaFonte(PapelDaFonte::Texto, TAMANHO_TEXTO));

    QLabel* creditos = novoTextoDoManual(CREDITOS, estiloDaFonte(PapelDaFonte::Texto, TAMANHO_TEXTO));
    creditos->setTextFormat(Qt::RichText);

    QLabel* versiculo = novoTextoDoManual(VERSICULO, QString("color: ") + COR_TITULO + "; font-style: italic; "
                                                         + estiloDaFonte(PapelDaFonte::Texto, TAMANHO_VERSICULO));
    versiculo->setTextFormat(Qt::PlainText);
    QLabel* referencia = novoTextoDoManual(REFERENCIA, estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_TEXTO));
    referencia->setTextFormat(Qt::PlainText);

    QPushButton* botaoFechar = new QPushButton("Fechar");
    connect(botaoFechar, &QPushButton::clicked, this, &QDialog::accept);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(MARGEM, MARGEM, MARGEM, MARGEM);
    layout->addWidget(titulo);
    layout->addWidget(subtitulo);
    layout->addSpacing(ESPACO);
    layout->addWidget(regras);
    layout->addSpacing(ESPACO);
    layout->addWidget(novaLinhaDoManual());
    layout->addSpacing(ESPACO);
    layout->addWidget(creditos);
    layout->addSpacing(ESPACO);
    layout->addWidget(novaLinhaDoManual());
    layout->addSpacing(ESPACO);
    layout->addWidget(versiculo);
    layout->addWidget(referencia);
    layout->addSpacing(ESPACO);
    layout->addWidget(botaoFechar, 0, Qt::AlignHCenter);
}
