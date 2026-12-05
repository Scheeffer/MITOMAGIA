#ifndef TELAREGRAS_H
#define TELAREGRAS_H

#include "TelaComFundo.h"

#include <QString>

class Catalogo;

// ------------------- TELA REGRAS --- //
// "Como jogar", aberta pelo botao Regras do menu. O texto e fixo e vem do
// documento de projeto (secao 5); nenhuma regra e decidida aqui. Os numeros
// das classes vem do Catalogo (herois.txt), para a tela nao repetir os dados.
// So emite o sinal de voltar; quem troca de tela e a JanelaPrincipal.

class TelaRegras : public TelaComFundo
{
    Q_OBJECT

public:
    explicit TelaRegras(const Catalogo& catalogo, QWidget* parent = nullptr);

signals:
    void voltarPedido();

protected:
    /* Vista do Monte Olimpo, com o veu leve dos menus */
    QString caminhoDoFundo() const override;
    int opacidadeDoVeu() const override;

private:
    const Catalogo& catalogo;

    /* Um quadro com o titulo em destaque e o texto embaixo */
    QWidget* criarBloco(const QString& titulo, const QString& texto) const;

    /* Vida, escudo e poder de cada classe, lidos do catalogo, e o estilo de jogo */
    QString textoDasClasses() const;
};

#endif // TELAREGRAS_H
