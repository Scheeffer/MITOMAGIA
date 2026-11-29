#ifndef TELAHISTORICO_H
#define TELAHISTORICO_H

#include <QWidget>

class Catalogo;
class Historico;
class QLabel;
class QTableWidget;

// ------------------- TELA HISTORICO --- //
// Partidas anteriores e estatisticas por heroi e por classe (RF15).
// So le o Historico: os numeros vem de Historico::vitorias()/derrotas().

class TelaHistorico : public QWidget
{
    Q_OBJECT

public:
    TelaHistorico(const Historico& historico, const Catalogo& catalogo, QWidget* parent = nullptr);

    /* Rele o historico e preenche as tabelas (chamado sempre que a tela abre) */
    void atualizar();

signals:
    void voltarPedido();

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
