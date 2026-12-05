#ifndef TELACOMFUNDO_H
#define TELACOMFUNDO_H

#include <QPixmap>
#include <QString>
#include <QWidget>

class QPaintEvent;
class QResizeEvent;

// ------------------- TELA COM FUNDO --- //
// Classe base de todas as telas do jogo: desenha uma imagem de fundo atras
// dos widgets (o Monte Olimpo nos menus, a mesa de marmore na partida).
//
// O que ela mostra de POO:
//   - heranca em varios niveis: QWidget -> TelaComFundo -> TelaMenu. A
//     TelaMenu herda daqui o desenho do fundo e, do QWidget, todo o resto;
//   - classe ABSTRATA: caminhoDoFundo() e um metodo virtual PURO (= 0, sem
//     corpo). Ninguem consegue criar uma "TelaComFundo" sozinha; cada tela
//     filha e obrigada a dizer qual e o seu fundo;
//   - virtual com implementacao PADRAO: opacidadeDoVeu() devolve 0 (sem veu).
//     A filha sobrescreve so se quiser escurecer o fundo;
//   - sobrescrita (override) de paintEvent e resizeEvent do QWidget: o Qt
//     chama esses metodos por um ponteiro de QWidget, e o polimorfismo leva
//     a execucao para a versao desta classe.
//
// Sem a imagem (arquivo ausente ou invalido), a tela pinta a cor solida da
// v1.1 e avisa uma vez no console: a mesma ideia do placeholder das cartas.

class TelaComFundo : public QWidget
{
    Q_OBJECT

public:
    explicit TelaComFundo(QWidget* parent = nullptr);

protected:
    /* Caminho da imagem no .qrc (ex.: ":/arte/fundos/olimpo.jpg"); cada tela diz o seu */
    virtual QString caminhoDoFundo() const = 0;

    /* Veu escuro por cima do fundo, de 0 (nenhum) a 255 (preto); padrao: 0 */
    virtual int opacidadeDoVeu() const;

    /* Desenha o fundo (ou a cor solida, sem imagem) e o veu */
    void paintEvent(QPaintEvent* evento) override;

    /* O tamanho mudou: refaz a escala do fundo */
    void resizeEvent(QResizeEvent* evento) override;

private:
    QPixmap original;     // a imagem como veio do .qrc
    QPixmap escalada;     // pronta para o tamanho atual da tela
    bool fundoProcurado;  // a imagem ja foi procurada (uma vez so, mesmo se faltar)

    /* Le a imagem na primeira chamada; sem ela, avisa uma vez no console */
    void carregarFundo();

    /* Escala "cobrir" para o tamanho atual; nao faz nada se o tamanho nao mudou */
    void escalarFundo();
};

#endif // TELACOMFUNDO_H
