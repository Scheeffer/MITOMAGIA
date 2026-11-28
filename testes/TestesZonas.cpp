#include "Testes.h"

#include "DadosDeTeste.h"

#include "modelo/Criatura.h"
#include "modelo/GeradorAleatorio.h"
#include "modelo/JogadorHumano.h"
#include "modelo/Mesa.h"
#include "modelo/PilhaDeCartas.h"

#include <vector>

// ------------------- CONSTANTES --- //

const int SEMENTE_ZONAS = 7;
const int CARTAS_NO_TESTE = 10;
const int LIMITE_MAO = 10;
const int LIMITE_MESA = 7;
const int CARTAS_ALEM_DO_LIMITE = 2;

// ------------------- TESTES DAS ZONAS --- //

void testarZonas(Verificador& verificador)
{
    verificador.secao("Deck, mao, descarte e mesa");

    // Cartas locais: a pilha so guarda ponteiros, nao e dona de nada
    std::vector<Criatura*> cartas;
    for (int i = 0; i < CARTAS_NO_TESTE; i++) {
        cartas.push_back(novaCriatura("Carta " + std::to_string(i), 1, 1));
    }

    PilhaDeCartas limitada(3);
    bool coube = limitada.adicionar(cartas[0]) && limitada.adicionar(cartas[1]) && limitada.adicionar(cartas[2]);
    verificador.verificar(coube && limitada.estaCheia(), "pilha com limite aceita ate o limite");
    verificador.verificar(!limitada.adicionar(cartas[3]) && limitada.quantidade() == 3,
                          "pilha cheia recusa carta");

    Carta* antiga = limitada.substituir(1, cartas[3]);
    verificador.verificar(antiga == cartas[1] && limitada.cartaEm(1) == cartas[3],
                          "substituir() troca a carta e mantem a posicao");
    verificador.verificar(limitada.remover(0) == cartas[0] && limitada.quantidade() == 2,
                          "remover() tira a carta da posicao");
    verificador.verificar(limitada.remover(9) == nullptr, "remover() com indice invalido devolve nullptr");

    // Embaralhar mantem as mesmas cartas
    PilhaDeCartas deck;
    for (int i = 0; i < CARTAS_NO_TESTE; i++) {
        deck.adicionar(cartas[i]);
    }
    GeradorAleatorio gerador(SEMENTE_ZONAS);
    deck.embaralhar(gerador);
    bool todasPresentes = deck.quantidade() == CARTAS_NO_TESTE;
    bool mudouOrdem = false;
    for (int i = 0; i < CARTAS_NO_TESTE; i++) {
        if (!deck.contem(cartas[i])) {
            todasPresentes = false;
        }
        if (deck.cartaEm(i) != cartas[i]) {
            mudouOrdem = true;
        }
    }
    verificador.verificar(todasPresentes, "embaralhar() mantem as mesmas 10 cartas");
    verificador.verificar(mudouOrdem, "embaralhar() muda a ordem");

    PilhaDeCartas destino;
    deck.transferirTudoPara(destino);
    verificador.verificar(deck.estaVazia() && destino.quantidade() == CARTAS_NO_TESTE,
                          "transferirTudoPara() move todas as cartas");

    // Mesa
    Mesa mesa;
    bool cabemSete = true;
    for (int i = 0; i < LIMITE_MESA; i++) {
        if (!mesa.adicionar(cartas[i])) {
            cabemSete = false;
        }
    }
    verificador.verificar(cabemSete && mesa.estaCheia(), "mesa aceita 7 criaturas");
    verificador.verificar(!mesa.adicionar(cartas[LIMITE_MESA]), "mesa cheia recusa a oitava criatura");
    verificador.verificar(!mesa.temProvocar(), "mesa sem Provocar");

    Mesa mesaComGuarda;
    Criatura* guarda = novaCriatura("Guarda", 1, 4, true);
    mesaComGuarda.adicionar(cartas[0]);
    mesaComGuarda.adicionar(guarda);
    verificador.verificar(mesaComGuarda.temProvocar(), "temProvocar() encontra a criatura com Provocar");

    for (int i = 0; i < CARTAS_NO_TESTE; i++) {
        delete cartas[i];
    }
    delete guarda;

    // Jogador: mao cheia vai para o descarte
    JogadorHumano jogador("Teste", Heroi("Zeus", ClasseHeroi::Deus, 30, 10, 5, 5));
    for (int i = 0; i < LIMITE_MAO + CARTAS_ALEM_DO_LIMITE; i++) {
        jogador.receberCarta(novaCriatura("Carta", 1, 1));
    }
    for (int i = 0; i < LIMITE_MAO + CARTAS_ALEM_DO_LIMITE; i++) {
        jogador.comprarCarta(gerador);
    }
    verificador.verificar(jogador.getMao().quantidade() == LIMITE_MAO, "mao nao passa de 10 cartas");
    verificador.verificar(jogador.getDescarte().quantidade() == CARTAS_ALEM_DO_LIMITE,
                          "carta comprada com mao cheia vai para o descarte");

    // Jogador: deck vazio recebe o descarte embaralhado
    JogadorHumano outro("Teste", Heroi("Zeus", ClasseHeroi::Deus, 30, 10, 5, 5));
    for (int i = 0; i < 3; i++) {
        outro.receberCarta(novaCriatura("Carta", 1, 1));
    }
    while (!outro.getDeck().estaVazia()) {
        outro.getDescarte().adicionar(outro.getDeck().retirarTopo());
    }
    outro.comprarCarta(gerador);
    verificador.verificar(outro.getMao().quantidade() == 1 && outro.getDeck().quantidade() == 2
                              && outro.getDescarte().estaVazia(),
                          "deck vazio: o descarte vira o novo deck antes da compra");
    verificador.verificar(outro.quantidadeCartas() == 3, "mover cartas entre zonas nao cria nem destroi cartas");
}
