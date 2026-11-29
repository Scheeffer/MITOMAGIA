#ifndef TELAMENU_H
#define TELAMENU_H

#include <QWidget>

// ------------------- TELA MENU --- //
// Menu inicial (RF01): Jogar, Histórico e Sair. So emite sinais; quem troca
// de tela e a JanelaPrincipal.

class TelaMenu : public QWidget
{
    Q_OBJECT

public:
    explicit TelaMenu(QWidget* parent = nullptr);

signals:
    void jogarPedido();
    void historicoPedido();
    void sairPedido();
};

#endif // TELAMENU_H
