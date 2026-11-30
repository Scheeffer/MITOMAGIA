#ifndef TESOURO_H
#define TESOURO_H

#include "ModificadorRenda.h"

#include <string>
#include <vector>

class Criatura;

// ------------------- TESOURO --- //
// Concentra todas as regras de Dracmas (DP09): estoque, renda e modificadores.
// Ninguem altera o estoque por fora: so por pagar(), receber() e retirar().

class Tesouro
{
public:
    Tesouro();

    // ------------------- TURNO --- //

    /* Renda +1 (ate 6), recebe a renda efetiva e desconta um turno dos modificadores */
    void iniciarTurno();

    // ------------------- DRACMAS --- //

    /* Paga o valor se houver estoque suficiente; senao recusa e nada muda */
    bool pagar(int valor);

    /* Soma ao estoque, que nunca passa de 10 (o excedente e perdido) */
    void receber(int valor);

    /* Tira ate valor Dracmas do estoque e devolve quanto tirou de fato (roubo) */
    int retirar(int valor);

    // ------------------- MODIFICADORES DE RENDA --- //

    void adicionarModificador(const ModificadorRenda& modificador);

    /* Remove os modificadores "enquanto na mesa" cuja origem e a criatura */
    void removerModificadoresDe(const Criatura* origem);

    /* Renda base somada aos modificadores, sempre entre 1 e 6 (RN13) */
    int rendaEfetiva() const;

    // ------------------- CONSULTA --- //

    int getEstoque() const;
    int getRenda() const;
    const std::vector<ModificadorRenda>& getModificadores() const;

private:
    const int RENDA_MAXIMA = 6;
    const int RENDA_MINIMA = 1;
    const int ESTOQUE_MAXIMO = 10;

    int estoque;
    int renda;
    std::vector<ModificadorRenda> modificadores;
};

// ------------------- TEXTO DA MOEDA (FUNCAO LIVRE) --- //

/* Quantia com singular e plural: "1 Dracma", "2 Dracmas" (log, texto das cartas e telas) */
std::string textoDracmas(int quantidade);

#endif // TESOURO_H
