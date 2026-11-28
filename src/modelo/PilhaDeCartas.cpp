#include "PilhaDeCartas.h"

#include "GeradorAleatorio.h"

// ------------------- CONSTRUTOR --- //

PilhaDeCartas::PilhaDeCartas(int limite)
    : limite(limite)
{
}

// ------------------- OPERACOES --- //

/* O topo da pilha e o fim do vector */
bool PilhaDeCartas::adicionar(Carta* carta)
{
    if (carta == nullptr || estaCheia()) {
        return false;
    }
    cartas.push_back(carta);
    return true;
}

Carta* PilhaDeCartas::retirarTopo()
{
    if (cartas.empty()) {
        return nullptr;
    }
    Carta* topo = cartas.back();
    cartas.pop_back();
    return topo;
}

Carta* PilhaDeCartas::remover(int indice)
{
    if (!indiceValido(indice)) {
        return nullptr;
    }
    Carta* removida = cartas[indice];
    cartas.erase(cartas.begin() + indice);
    return removida;
}

/* A nova carta ocupa a mesma posicao: os indices das outras nao mudam */
Carta* PilhaDeCartas::substituir(int indice, Carta* nova)
{
    if (!indiceValido(indice) || nova == nullptr) {
        return nullptr;
    }
    Carta* antiga = cartas[indice];
    cartas[indice] = nova;
    return antiga;
}

/* Do fim para o comeco: troca cada posicao i com uma posicao sorteada entre 0 e i */
void PilhaDeCartas::embaralhar(GeradorAleatorio& gerador)
{
    for (int i = quantidade() - 1; i > 0; i--) {
        int j = gerador.inteiro(0, i);
        Carta* temporaria = cartas[i];
        cartas[i] = cartas[j];
        cartas[j] = temporaria;
    }
}

/* Para se o destino encher; o que sobrar continua nesta pilha */
void PilhaDeCartas::transferirTudoPara(PilhaDeCartas& destino)
{
    while (!estaVazia() && !destino.estaCheia()) {
        destino.adicionar(retirarTopo());
    }
}

// ------------------- CONSULTA --- //

int PilhaDeCartas::quantidade() const
{
    return static_cast<int>(cartas.size());
}

Carta* PilhaDeCartas::cartaEm(int indice) const
{
    if (!indiceValido(indice)) {
        return nullptr;
    }
    return cartas[indice];
}

bool PilhaDeCartas::contem(const Carta* carta) const
{
    for (int i = 0; i < quantidade(); i++) {
        if (cartas[i] == carta) {
            return true;
        }
    }
    return false;
}

bool PilhaDeCartas::estaVazia() const
{
    return cartas.empty();
}

bool PilhaDeCartas::estaCheia() const
{
    return limite != SEM_LIMITE && quantidade() >= limite;
}

int PilhaDeCartas::getLimite() const
{
    return limite;
}

bool PilhaDeCartas::indiceValido(int indice) const
{
    return indice >= 0 && indice < quantidade();
}
