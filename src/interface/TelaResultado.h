#ifndef TELARESULTADO_H
#define TELARESULTADO_H

#include "TelaComFundo.h"

class Partida;
class QLabel;

// ------------------- TELA RESULTADO --- //
// Vitoria ou derrota com o resumo da partida (RF14): turnos, dano causado e
// cartas jogadas. Guarda so um ponteiro para a Partida, que pertence a
// JanelaPrincipal.

class TelaResultado : public TelaComFundo
{
    Q_OBJECT

public:
    explicit TelaResultado(QWidget* parent = nullptr);

    /* Le o resultado e o resumo da partida terminada */
    void mostrar(Partida* novaPartida);

    /* Esquece a partida antes de a JanelaPrincipal fazer delete dela */
    void desligar();

signals:
    void voltarAoMenuPedido();

protected:
    /* Vista do Monte Olimpo, com o veu leve dos menus */
    QString caminhoDoFundo() const override;
    int opacidadeDoVeu() const override;

private:
    Partida* partida;
    QLabel* titulo;
    QLabel* confronto;
    QLabel* resumo;
};

#endif // TELARESULTADO_H
