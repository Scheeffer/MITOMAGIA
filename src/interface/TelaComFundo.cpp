#include "TelaComFundo.h"

#include <QColor>
#include <QPainter>
#include <QPaintEvent>
#include <QResizeEvent>
#include <QSize>
#include <QtGlobal>
#include <QtMath>

// ------------------- CONSTANTES --- //

/* Cor da janela na v1.1, usada quando a imagem nao existe */
const char* const COR_FUNDO_SEM_IMAGEM = "#1d2333";

// ------------------- CONSTRUTOR --- //

/* A imagem NAO e carregada aqui. Durante este construtor o objeto ainda e so
   uma TelaComFundo: a parte TelaMenu (ou outra filha) so passa a existir
   depois. Uma chamada virtual feita aqui nao chega a versao da filha; como
   caminhoDoFundo() e virtual pura, seria comportamento indefinido (com o
   GCC, o programa costuma parar com "pure virtual method called"). Por isso
   a imagem e lida no primeiro resizeEvent ou paintEvent, com o objeto pronto. */
TelaComFundo::TelaComFundo(QWidget* parent)
    : QWidget(parent),
      original(),
      escalada(),
      fundoProcurado(false)
{
}

// ------------------- VIRTUAL COM PADRAO --- //

int TelaComFundo::opacidadeDoVeu() const
{
    return 0;
}

// ------------------- EVENTOS --- //

void TelaComFundo::paintEvent(QPaintEvent* evento)
{
    Q_UNUSED(evento);
    carregarFundo();
    escalarFundo();

    QPainter pintor(this);
    if (escalada.isNull()) {
        pintor.fillRect(rect(), QColor(COR_FUNDO_SEM_IMAGEM));
        return;
    }
    pintor.drawPixmap(0, 0, escalada);
    int veu = opacidadeDoVeu();
    if (veu > 0) {
        pintor.fillRect(rect(), QColor(0, 0, 0, veu));
    }
}

void TelaComFundo::resizeEvent(QResizeEvent* evento)
{
    carregarFundo();
    escalarFundo();
    QWidget::resizeEvent(evento);
}

// ------------------- FUNDO --- //

void TelaComFundo::carregarFundo()
{
    if (fundoProcurado) {
        return;
    }
    fundoProcurado = true;
    QString caminho = caminhoDoFundo();
    if (!original.load(caminho)) {
        qWarning("[aviso] fundo %s ausente ou invalido: a tela usa a cor solida", qPrintable(caminho));
    }
}

/* "Cobrir": a imagem cresce, sem distorcer, ate nao sobrar canto vazio; o que
   passa da tela e cortado igualmente dos dois lados, e o centro da imagem
   fica no centro da tela. Medidas em pixels reais (devicePixelRatio), para o
   fundo ficar nitido em telas com escala de 125%, 150%... */
void TelaComFundo::escalarFundo()
{
    if (original.isNull()) {
        return;
    }
    qreal escala = devicePixelRatioF();
    QSize alvo(qCeil(width() * escala), qCeil(height() * escala));
    if (alvo.isEmpty() || escalada.size() == alvo) {
        return;
    }
    QPixmap ampliada = original.scaled(alvo, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    int sobraX = (ampliada.width() - alvo.width()) / 2;
    int sobraY = (ampliada.height() - alvo.height()) / 2;
    escalada = ampliada.copy(sobraX, sobraY, alvo.width(), alvo.height());
    escalada.setDevicePixelRatio(escala);
}
