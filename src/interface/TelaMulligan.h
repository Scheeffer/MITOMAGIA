#ifndef TELAMULLIGAN_H
#define TELAMULLIGAN_H

#include "TelaComFundo.h"

#include <vector>

class Partida;
class QHBoxLayout;
class QLabel;
class WidgetCarta;

// ------------------- TELA MULLIGAN --- //
// Mostra a mao inicial (RN03): o jogador marca as cartas que quer trocar e
// confirma. A troca em si e feita por Partida::trocarCartasMulligan().

class TelaMulligan : public TelaComFundo
{
    Q_OBJECT

public:
    explicit TelaMulligan(QWidget* parent = nullptr);

    /* Mostra a mao inicial do jogador, sem nenhuma carta marcada */
    void mostrar(Partida* novaPartida);

    /* Esquece a partida antes de a JanelaPrincipal fazer delete dela */
    void desligar();

signals:
    void mulliganConcluido();

protected:
    /* Mesa de marmore branco; sem veu (vale o padrao da TelaComFundo) */
    QString caminhoDoFundo() const override;

private slots:
    /* Marca ou desmarca a carta clicada */
    void cartaClicada();

    /* Troca as cartas marcadas e avisa que o mulligan acabou */
    void confirmarClicado();

private:
    Partida* partida;
    std::vector<WidgetCarta*> cartas;
    std::vector<bool> marcadas;
    QHBoxLayout* linhaCartas;
    QLabel* confronto;
    QLabel* quemComeca;

    /* Garante um WidgetCarta para cada carta da mao (criados uma vez, reaproveitados) */
    void prepararWidgets(int quantidade);

    void atualizar();
};

#endif // TELAMULLIGAN_H
