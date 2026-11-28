#ifndef MESA_H
#define MESA_H

#include <vector>

class Criatura;

// ------------------- MESA --- //
// Criaturas em campo de um jogador, no maximo 7 (RN29).
// Agregacao: so guarda ponteiros; o dono das criaturas e o Jogador (DP01).

class Mesa
{
public:
    Mesa();

    // ------------------- OPERACOES --- //

    /* Coloca a criatura em campo; recusa (false) se a mesa estiver cheia */
    bool adicionar(Criatura* criatura);

    /* Tira a criatura da posicao; nullptr se a posicao nao existir */
    Criatura* remover(int indice);

    /* Inicio do turno do dono: libera o ataque de todas as criaturas */
    void novoTurno();

    // ------------------- CONSULTA --- //

    /* true se alguma criatura tem Provocar (RN22) */
    bool temProvocar() const;

    bool estaCheia() const;
    bool estaVazia() const;
    int quantidade() const;
    Criatura* criaturaEm(int indice) const;
    bool contem(const Criatura* criatura) const;

private:
    const int LIMITE = 7;

    std::vector<Criatura*> criaturas;
};

#endif // MESA_H
