#ifndef BALAODEFALA_H
#define BALAODEFALA_H

#include <QPoint>
#include <QString>
#include <QWidget>

class QPaintEvent;
class QTimer;

// ------------------- BALAO DE FALA --- //
// Balao de historia em quadrinhos: fundo claro, texto escuro e uma "ponta"
// apontando para quem fala. Aparece no ponto pedido e some sozinho depois de
// uns 2,5 s. E usado no easter egg do Cronos, na partida.
//
// Por que uma classe propria, e nao o BalaoDeValor: o formato (retangulo com
// ponta) e desenhado a mao, o que uma folha de estilo de QLabel nao faz; e o
// comportamento e outro (fica parado e e reaproveitado, em vez de subir e se
// apagar).
//
// O que ele mostra de POO:
//   - heranca de QWidget com paintEvent sobrescrito: o desenho e todo do balao;
//   - encapsulamento: a tela so chama falarEm() e calar(); o temporizador e o
//     tamanho ficam escondidos aqui dentro.

class BalaoDeFala : public QWidget
{
    Q_OBJECT

public:
    BalaoDeFala(const QString& fala, QWidget* parent);

    /* Aparece com a ponta tocando o ponto (coordenadas do pai) e some sozinho depois de ~2,5 s */
    void falarEm(const QPoint& ponta);

    /* true enquanto o balao estiver na tela */
    bool estaFalando() const;

public slots:
    /* Esconde o balao e cancela o temporizador */
    void calar();

protected:
    void paintEvent(QPaintEvent* evento) override;

private:
    QString fala;
    QTimer* temporizador;
};

#endif // BALAODEFALA_H
