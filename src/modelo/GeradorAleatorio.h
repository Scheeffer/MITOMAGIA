#ifndef GERADORALEATORIO_H
#define GERADORALEATORIO_H

#include <QRandomGenerator>

// ------------------- GERADOR ALEATORIO --- //
// Unico ponto de aleatoriedade do jogo (DP06). Encapsula o QRandomGenerator:
// e a unica classe do modelo que inclui um cabecalho do Qt.
// Com semente fixa, a mesma sequencia se repete (RNF08: ensaiar a apresentacao).

class GeradorAleatorio
{
public:
    // ------------------- CONSTRUTORES --- //

    /* Semente sorteada: cada partida e diferente */
    GeradorAleatorio();

    /* Semente fixa: a partida pode ser reproduzida (sobrecarga de construtor) */
    explicit GeradorAleatorio(int semente);

    // ------------------- SORTEIO --- //

    /* Inteiro entre minimo e maximo, os dois inclusive */
    int inteiro(int minimo, int maximo);

    // ------------------- CONSULTA --- //

    int getSemente() const;

private:
    int semente;
    QRandomGenerator motor;
};

#endif // GERADORALEATORIO_H
