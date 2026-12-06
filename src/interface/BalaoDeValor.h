#ifndef BALAODEVALOR_H
#define BALAODEVALOR_H

#include <QColor>
#include <QLabel>
#include <QPoint>
#include <QString>

class QGraphicsOpacityEffect;
class QParallelAnimationGroup;

// ------------------- BALAO DE VALOR --- //
// Numero que aparece por um instante sobre uma carta ou um heroi: "−3", "+2",
// "+2/+0" ou "−Proteção". Nasce no ponto pedido, sobe uns 30 px, some em
// cerca de 0,9 s e se apaga sozinho. A TelaPartida cria um balao para cada
// EventoBatalha que a Partida devolve depois de uma acao.
//
// O que ele mostra de POO:
//   - heranca: um BalaoDeValor E um QLabel. O texto, a pilula escura e a borda
//     colorida vem da folha de estilo do proprio QLabel; o balao so acrescenta
//     a animacao;
//   - composicao pelo pai do Qt: a animacao e o efeito de transparencia sao
//     filhos do balao e morrem com ele;
//   - slots nomeados no lugar de lambdas: comecar() depois do atraso e
//     terminar(), que chama deleteLater(), no fim da animacao.

class BalaoDeValor : public QLabel
{
    Q_OBJECT

public:
    /* centro: ponto do pai em que o balao nasce; atrasoMs: espera antes de aparecer (fila no mesmo alvo) */
    BalaoDeValor(const QString& texto, const QColor& cor, const QPoint& centro, int atrasoMs, QWidget* parent);

private slots:
    /* Fim do atraso: aparece e comeca a subir */
    void comecar();

    /* Fim da animacao: o balao se apaga (deleteLater, seguro dentro de um slot) */
    void terminar();

private:
    QGraphicsOpacityEffect* transparencia;
    QParallelAnimationGroup* animacao;
};

#endif // BALAODEVALOR_H
