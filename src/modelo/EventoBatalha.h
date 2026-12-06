#ifndef EVENTOBATALHA_H
#define EVENTOBATALHA_H

#include "Alvo.h"
#include "Atributos.h"
#include "Enumeracoes.h"

#include <string>

// ------------------- EVENTO DE BATALHA --- //
// Uma mudanca de numero que aconteceu num heroi ou numa criatura durante uma
// acao: dano na vida ou no escudo, cura, bonus de ataque/vida ou a Protecao
// que absorveu um golpe. A Partida registra os eventos na ordem em que
// acontecem, e a tela os transforma em baloes sobre as cartas e os herois.
//
// O que ela mostra de POO:
//   - classe de VALOR: so guarda dados e e copiada livremente (vai e volta
//     dentro de um std::vector), sem new nem delete;
//   - SOBRECARGA de construtores, como no Efeito: um construtor para os
//     eventos de um numero so (dano, cura, Protecao) e outro para o bonus,
//     que ja chega pronto como Atributos;
//   - getters const: depois de criado, o evento nao muda.
//
// O Alvo e guardado ate a tela consumir os eventos (ajuste do DP07). E seguro
// pelo DP01: a carta continua existindo no descarte ate a Partida acabar.

class EventoBatalha
{
public:
    // ------------------- CONSTRUTORES (SOBRECARGA) --- //

    /* Dano na vida ou no escudo, cura ou Protecao perdida (quantidade 0) */
    EventoBatalha(const Alvo& alvo, TipoEventoBatalha tipo, int quantidade);

    /* Bonus de ataque/vida (tipo Bonus) */
    EventoBatalha(const Alvo& alvo, const Atributos& bonus);

    // ------------------- CONSULTA --- //

    const Alvo& getAlvo() const;
    TipoEventoBatalha getTipo() const;
    int getQuantidade() const;
    const Atributos& getBonus() const;

    /* Texto do balao: "−3", "+2", "+2/+0" ou "−Proteção" */
    std::string texto() const;

private:
    Alvo alvo;
    TipoEventoBatalha tipo;
    int quantidade;
    Atributos bonus;
};

#endif // EVENTOBATALHA_H
