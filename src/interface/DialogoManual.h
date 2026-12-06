#ifndef DIALOGOMANUAL_H
#define DIALOGOMANUAL_H

#include <QDialog>

// ------------------- DIALOGO MANUAL --- //
// Easter egg do menu: clicar no subtitulo ("...ninguém leu o manual") abre
// "O Manual", uma janela em tom de pergaminho com regras de brincadeira, os
// creditos do projeto e um versiculo no fim.
//
// O que ele mostra de POO:
//   - heranca de QDialog: a janela modal, o botao de fechar (accept) e o
//     exec() vem prontos da classe base; esta classe so monta o conteudo;
//   - encapsulamento: os textos ficam no .cpp, e quem abre o manual so cria
//     o dialogo e chama exec().

class DialogoManual : public QDialog
{
    Q_OBJECT

public:
    explicit DialogoManual(QWidget* parent = nullptr);
};

#endif // DIALOGOMANUAL_H
