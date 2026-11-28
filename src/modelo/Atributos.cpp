#include "Atributos.h"

// ------------------- CONSTRUTOR --- //

Atributos::Atributos(int ataque, int vida)
    : ataque(ataque),
      vida(vida)
{
}

// ------------------- OPERADORES --- //

/* Devolve um novo objeto; nenhum dos dois operandos e alterado */
Atributos Atributos::operator+(const Atributos& outro) const
{
    return Atributos(ataque + outro.ataque, vida + outro.vida);
}

bool Atributos::operator==(const Atributos& outro) const
{
    return ataque == outro.ataque && vida == outro.vida;
}

// ------------------- CONSULTA --- //

int Atributos::getAtaque() const
{
    return ataque;
}

int Atributos::getVida() const
{
    return vida;
}
