#ifndef TESTES_H
#define TESTES_H

#include "Verificador.h"

// ------------------- GRUPOS DE TESTES --- //
// Uma funcao por area do modelo; cada uma fica no seu arquivo Testes<Area>.cpp
// e e chamada pelo main.

/* GeradorAleatorio: limites do sorteio e repeticao com semente fixa */
void testarGeradorAleatorio(Verificador& verificador);

/* Tesouro: renda 1 a 6, estoque ate 10, pagar/retirar e modificadores de renda */
void testarTesouro(Verificador& verificador);

/* Heroi: escudo antes da vida, cura e poder 1 vez por turno */
void testarHeroi(Verificador& verificador);

/* Atributos, Carta, Criatura: operadores, clonar, Protecao, dano mutuo, buff e texto */
void testarCartas(Verificador& verificador);

/* PilhaDeCartas, Mesa e compra de cartas do Jogador */
void testarZonas(Verificador& verificador);

/* Partida: turno, combate, efeitos, gatilhos e partidas simuladas contra a IA */
void testarPartida(Verificador& verificador);

/* Eventos de batalha (baloes): dano, escudo, cura, bonus, Protecao e a ordem deles */
void testarEventos(Verificador& verificador);

/* Deck de 20 e as 20 cartas da v1.2: copias, textos e efeitos */
void testarCartasNovas(Verificador& verificador);

/* Persistencia: cartas.txt, herois.txt, historico e opcoes */
void testarPersistencia(Verificador& verificador);

#endif // TESTES_H
