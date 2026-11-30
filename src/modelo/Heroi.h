#ifndef HEROI_H
#define HEROI_H

#include "Enumeracoes.h"

#include <string>

// ------------------- HEROI --- //
// Personagem do jogador: vida, escudo e poder. A classe (Deus, Semideus, Tita)
// so muda os numeros, que vem de herois.txt (DP03: sem subclasses).

class Heroi
{
public:
    // ------------------- CONSTRUTOR --- //

    Heroi(const std::string& personagem, ClasseHeroi classe, int vida, int escudo,
          int danoPoder, int custoPoder);

    // ------------------- REGRAS --- //

    /* O escudo absorve o dano antes da vida (RN15); devolve o dano efetivo (o que saiu do escudo e da vida) */
    int receberDano(int dano);

    /* Restaura vida sem passar do maximo; o escudo nao se regenera */
    void curar(int quantidade);

    /* O poder exige Dracmas suficientes e so pode ser usado 1 vez por turno (RN16) */
    bool podeUsarPoder(int dracmas) const;

    /* Registra que o poder ja foi usado neste turno */
    void marcarPoderUsado();

    /* Libera o poder no inicio do turno do dono */
    void novoTurno();

    /* O heroi perde quando a vida chega a zero (RN08) */
    bool estaVivo() const;

    // ------------------- CONSULTA --- //

    const std::string& getPersonagem() const;
    ClasseHeroi getClasse() const;
    int getVida() const;
    int getVidaMaxima() const;
    int getEscudo() const;
    int getDanoPoder() const;
    int getCustoPoder() const;
    bool foiPoderUsado() const;

private:
    std::string personagem;
    ClasseHeroi classe;
    int vida;
    int vidaMaxima;
    int escudo;
    int danoPoder;
    int custoPoder;
    bool poderUsado;
};

#endif // HEROI_H
