#ifndef TELAMENU_H
#define TELAMENU_H

#include "TelaComFundo.h"

// ------------------- TELA MENU --- //
// Menu inicial (RF01): Jogar, Regras, Histórico e Sair. So emite sinais; quem
// troca de tela e a JanelaPrincipal. O fundo vem da TelaComFundo.
// Easter egg: clicar no subtitulo abre "O Manual" (DialogoManual).

class TelaMenu : public TelaComFundo
{
    Q_OBJECT

public:
    explicit TelaMenu(QWidget* parent = nullptr);

signals:
    void jogarPedido();
    void regrasPedido();
    void historicoPedido();
    void sairPedido();

private slots:
    /* Clique no subtitulo: abre O Manual */
    void abrirManual();

protected:
    /* Vista do Monte Olimpo, com o veu leve dos menus */
    QString caminhoDoFundo() const override;
    int opacidadeDoVeu() const override;
};

#endif // TELAMENU_H
