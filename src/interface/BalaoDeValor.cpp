#include "BalaoDeValor.h"

#include "Estilo.h"

#include <QEasingCurve>
#include <QGraphicsOpacityEffect>
#include <QParallelAnimationGroup>
#include <QPropertyAnimation>
#include <QTimer>

// ------------------- CONSTANTES --- //

const int DURACAO_MS = 900;
const int SUBIDA_PX = 30;
const int TAMANHO_TEXTO = 20;
const int ESPESSURA_BORDA = 2;
const int RAIO_PILULA = 14;
const int RECUO_VERTICAL = 2;
const int RECUO_HORIZONTAL = 10;
const char* const COR_PILULA = "#121622";
const int OPACIDADE_PILULA = 235;

/* Fracao da duracao em que o balao comeca a sumir: ate ali fica opaco, legivel */
const double INICIO_DO_SUMICO = 0.55;
const double OPACO = 1.0;
const double INVISIVEL = 0.0;

// ------------------- CONSTRUTOR --- //

/* O balao nasce escondido e so aparece depois do atraso; nao recebe cliques (o jogo continua por baixo) */
BalaoDeValor::BalaoDeValor(const QString& texto, const QColor& cor, const QPoint& centro, int atrasoMs,
                           QWidget* parent)
    : QLabel(texto, parent),
      transparencia(new QGraphicsOpacityEffect(this)),
      animacao(new QParallelAnimationGroup(this))
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAlignment(Qt::AlignCenter);
    QColor pilula(COR_PILULA);
    pilula.setAlpha(OPACIDADE_PILULA);
    setStyleSheet(QString("background-color: rgba(%1, %2, %3, %4); color: %5; border: %6px solid %5; "
                          "border-radius: %7px; padding: %8px %9px; ")
                      .arg(pilula.red()).arg(pilula.green()).arg(pilula.blue()).arg(pilula.alpha())
                      .arg(cor.name()).arg(ESPESSURA_BORDA).arg(RAIO_PILULA).arg(RECUO_VERTICAL)
                      .arg(RECUO_HORIZONTAL)
                  + estiloDaFonte(PapelDaFonte::Destaque, TAMANHO_TEXTO));
    adjustSize();
    setGraphicsEffect(transparencia);
    hide();

    QPoint inicio(centro.x() - width() / 2, centro.y() - height() / 2);
    move(inicio);

    QPropertyAnimation* subida = new QPropertyAnimation(this, "pos", animacao);
    subida->setDuration(DURACAO_MS);
    subida->setStartValue(inicio);
    subida->setEndValue(inicio - QPoint(0, SUBIDA_PX));
    subida->setEasingCurve(QEasingCurve::OutCubic);

    QPropertyAnimation* sumico = new QPropertyAnimation(transparencia, "opacity", animacao);
    sumico->setDuration(DURACAO_MS);
    sumico->setKeyValueAt(0.0, OPACO);
    sumico->setKeyValueAt(INICIO_DO_SUMICO, OPACO);
    sumico->setKeyValueAt(1.0, INVISIVEL);

    animacao->addAnimation(subida);
    animacao->addAnimation(sumico);
    connect(animacao, &QParallelAnimationGroup::finished, this, &BalaoDeValor::terminar);

    // O balao e o "contexto" do temporizador: se ele for apagado antes, o disparo e cancelado
    QTimer::singleShot(atrasoMs, this, &BalaoDeValor::comecar);
}

// ------------------- SLOTS --- //

void BalaoDeValor::comecar()
{
    show();
    raise();
    animacao->start();
}

void BalaoDeValor::terminar()
{
    deleteLater();
}
