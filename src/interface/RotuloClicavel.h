#ifndef ROTULOCLICAVEL_H
#define ROTULOCLICAVEL_H

#include <QLabel>
#include <QString>

class QMouseEvent;

// ------------------- ROTULO CLICAVEL --- //
// Um QLabel que avisa quando recebe um clique com o botao esquerdo. Continua
// parecendo um texto comum (sem cursor de mao, sem destaque): e usado nos
// easter eggs, no subtitulo do menu e no relogio da partida.
//
// O que ele mostra de POO:
//   - heranca para acrescentar comportamento: tudo o que um QLabel faz
//     continua igual; so o clique ganha um sinal novo;
//   - sobrescrita (override) de mousePressEvent: o Qt chama o metodo pelo
//     ponteiro de QWidget, e a versao desta classe e a que roda;
//   - depois de avisar, o clique segue para a versao da classe base, que o
//     ignora: a tela de baixo continua recebendo o clique como antes.

class RotuloClicavel : public QLabel
{
    Q_OBJECT

public:
    explicit RotuloClicavel(const QString& texto = QString(), QWidget* parent = nullptr);

signals:
    /* Clique com o botao esquerdo */
    void clicado();

protected:
    void mousePressEvent(QMouseEvent* evento) override;
};

#endif // ROTULOCLICAVEL_H
