#include "Mesa.h"

#include "Criatura.h"

// ------------------- CONSTRUTOR --- //

Mesa::Mesa()
{
}

// ------------------- OPERACOES --- //

bool Mesa::adicionar(Criatura* criatura)
{
    if (criatura == nullptr || estaCheia()) {
        return false;
    }
    criaturas.push_back(criatura);
    return true;
}

Criatura* Mesa::remover(int indice)
{
    if (indice < 0 || indice >= quantidade()) {
        return nullptr;
    }
    Criatura* removida = criaturas[indice];
    criaturas.erase(criaturas.begin() + indice);
    return removida;
}

void Mesa::novoTurno()
{
    for (int i = 0; i < quantidade(); i++) {
        criaturas[i]->novoTurno();
    }
}

// ------------------- CONSULTA --- //

bool Mesa::temProvocar() const
{
    for (int i = 0; i < quantidade(); i++) {
        if (criaturas[i]->temProvocar()) {
            return true;
        }
    }
    return false;
}

bool Mesa::estaCheia() const
{
    return quantidade() >= LIMITE;
}

bool Mesa::estaVazia() const
{
    return criaturas.empty();
}

int Mesa::quantidade() const
{
    return static_cast<int>(criaturas.size());
}

Criatura* Mesa::criaturaEm(int indice) const
{
    if (indice < 0 || indice >= quantidade()) {
        return nullptr;
    }
    return criaturas[indice];
}

bool Mesa::contem(const Criatura* criatura) const
{
    for (int i = 0; i < quantidade(); i++) {
        if (criaturas[i] == criatura) {
            return true;
        }
    }
    return false;
}
