#ifndef TELAHISTORICO_H
#define TELAHISTORICO_H

#include "TelaComFundo.h"

class Catalogo;
class Historico;
class QLabel;
class QTableWidget;

// ------------------- TELA HISTORICO --- //
// Partidas anteriores e estatisticas por heroi e por classe (RF15).
// So le o Historico: os numeros vem de Historico::vitorias()/derrotas().

class TelaHistorico : public TelaComFundo
{
    Q_OBJECT

public:
    TelaHistorico(const Historico& historico, const Catalogo& catalogo, QWidget* parent = nullptr);

    /* Rele o historico e preenche as tabelas (chamado sempre que a tela abre) */
    void atualizar();

signals:
    void voltarPedido();

protected:
    /* Vista do Monte Olimpo, com o veu leve dos menus */
    QString caminhoDoFundo() const override;
    int opacidadeDoVeu() const override;

private:
    const Historico& historico;
    const Catalogo& catalogo;
    QTableWidget* tabelaPartidas;
    QTableWidget* tabelaHerois;
    QLabel* resumoClasses;

    void preencherPartidas();
    void preencherHerois();
    void preencherResumoClasses();
};

#endif // TELAHISTORICO_H
