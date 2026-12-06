#include "BalaoDeFala.h"

#include "Estilo.h"

#include <QColor>
#include <QFontMetrics>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QRectF>
#include <QTimer>

// ------------------- CONSTANTES --- //

const int DURACAO_FALA_MS = 2500;
const int TAMANHO_TEXTO = 16;
const int RECUO_HORIZONTAL = 16;
const int RECUO_VERTICAL = 10;
const int ALTURA_PONTA = 16;
const int BASE_PONTA = 18;
/* Distancia da borda esquerda do balao ate a ponta: a ponta fica perto da esquerda, sobre o retrato */
const int POSICAO_PONTA = 34;
const double RAIO_BALAO = 14.0;
const double ESPESSURA_CONTORNO = 2.0;
const double MEIO_CONTORNO = 1.0;
const char* const COR_FUNDO = "#fffaf0";
const char* const COR_CONTORNO = "#2a2116";
const char* const COR_TEXTO = "#2a2116";

// ------------------- CONSTRUTOR --- //

/* O tamanho sai da largura do texto; o balao nasce escondido e nao recebe cliques */
BalaoDeFala::BalaoDeFala(const QString& fala, QWidget* parent)
    : QWidget(parent),
      fala(fala),
      temporizador(new QTimer(this))
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setFont(fonteDoPapel(PapelDaFonte::TextoNegrito, TAMANHO_TEXTO));
    QFontMetrics medidas(font());
    setFixedSize(medidas.horizontalAdvance(fala) + 2 * RECUO_HORIZONTAL,
                 medidas.height() + 2 * RECUO_VERTICAL + ALTURA_PONTA);
    hide();

    temporizador->setSingleShot(true);
    temporizador->setInterval(DURACAO_FALA_MS);
    connect(temporizador, &QTimer::timeout, this, &BalaoDeFala::calar);
}

// ------------------- FALA --- //

void BalaoDeFala::falarEm(const QPoint& ponta)
{
    move(ponta.x() - POSICAO_PONTA, ponta.y() - height());
    show();
    raise();
    temporizador->start();
}

bool BalaoDeFala::estaFalando() const
{
    return isVisible();
}

void BalaoDeFala::calar()
{
    temporizador->stop();
    hide();
}

// ------------------- DESENHO --- //

/* Retangulo arredondado com a ponta embaixo, num contorno so (QPainterPath) */
void BalaoDeFala::paintEvent(QPaintEvent* evento)
{
    Q_UNUSED(evento);
    QPainter pintor(this);
    pintor.setRenderHint(QPainter::Antialiasing);

    QRectF corpo(MEIO_CONTORNO, MEIO_CONTORNO, width() - ESPESSURA_CONTORNO,
                 height() - ALTURA_PONTA - ESPESSURA_CONTORNO);
    QPainterPath contorno;
    contorno.addRoundedRect(corpo, RAIO_BALAO, RAIO_BALAO);
    QPainterPath ponta;
    ponta.moveTo(POSICAO_PONTA - BASE_PONTA / 2.0, corpo.bottom() - ESPESSURA_CONTORNO);
    ponta.lineTo(POSICAO_PONTA, height() - MEIO_CONTORNO);
    ponta.lineTo(POSICAO_PONTA + BASE_PONTA / 2.0, corpo.bottom() - ESPESSURA_CONTORNO);
    ponta.closeSubpath();
    contorno = contorno.united(ponta);

    pintor.setPen(QPen(QColor(COR_CONTORNO), ESPESSURA_CONTORNO));
    pintor.setBrush(QColor(COR_FUNDO));
    pintor.drawPath(contorno);

    pintor.setPen(QColor(COR_TEXTO));
    pintor.drawText(corpo, Qt::AlignCenter, fala);
}
