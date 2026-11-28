#ifndef PILHADECARTAS_H
#define PILHADECARTAS_H

#include <vector>

class Carta;
class GeradorAleatorio;

// ------------------- CONSTANTES --- //

// Limite 0 significa pilha sem limite (deck e descarte).
const int SEM_LIMITE = 0;

// ------------------- PILHA DE CARTAS --- //
// Sequencia de cartas com limite opcional: deck, mao e descarte sao instancias
// desta mesma classe (DP04). Agregacao: so guarda ponteiros, nunca faz delete;
// o dono das cartas e o Jogador (DP01).

class PilhaDeCartas
{
public:
    // ------------------- CONSTRUTOR --- //

    /* Parametro padrao: sem limite */
    explicit PilhaDeCartas(int limite = SEM_LIMITE);

    // ------------------- OPERACOES --- //

    /* Coloca no topo; recusa (false) se a carta for nula ou a pilha estiver cheia */
    bool adicionar(Carta* carta);

    /* Tira a carta do topo; nullptr se a pilha estiver vazia */
    Carta* retirarTopo();

    /* Tira a carta da posicao; nullptr se a posicao nao existir */
    Carta* remover(int indice);

    /* Troca a carta da posicao pela nova e devolve a antiga (mulligan) */
    Carta* substituir(int indice, Carta* nova);

    /* Fisher-Yates feito a mao, com o GeradorAleatorio */
    void embaralhar(GeradorAleatorio& gerador);

    /* Move todas as cartas para o destino (descarte que vira deck, RN31) */
    void transferirTudoPara(PilhaDeCartas& destino);

    // ------------------- CONSULTA --- //

    int quantidade() const;
    Carta* cartaEm(int indice) const;
    bool contem(const Carta* carta) const;
    bool estaVazia() const;
    bool estaCheia() const;
    int getLimite() const;

private:
    std::vector<Carta*> cartas;
    int limite;

    bool indiceValido(int indice) const;
};

#endif // PILHADECARTAS_H
