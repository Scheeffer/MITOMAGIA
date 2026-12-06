#include "RotuloClicavel.h"

#include <QMouseEvent>

// ------------------- CONSTRUTOR --- //

RotuloClicavel::RotuloClicavel(const QString& texto, QWidget* parent)
    : QLabel(texto, parent)
{
}

// ------------------- EVENTOS --- //

/* Avisa e repassa: o QLabel ignora o clique, que sobe para a tela (ex.: cancelar a selecao na partida) */
void RotuloClicavel::mousePressEvent(QMouseEvent* evento)
{
    if (evento->button() == Qt::LeftButton) {
        emit clicado();
    }
    QLabel::mousePressEvent(evento);
}
