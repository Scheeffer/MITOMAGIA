#ifndef FEITICO_H
#define FEITICO_H

#include "Carta.h"

// ------------------- FEITICO --- //
// Carta de efeito imediato: aplica os efeitos "Ao jogar" e vai para o descarte.

class Feitico : public Carta
{
public:
    // ------------------- CONSTRUTOR --- //

    Feitico(const std::string& id, const std::string& nome, int custo, ClasseCarta classe,
            const std::string& caminhoArte);

    // ------------------- COMPORTAMENTO POLIMORFICO --- //

    /* Aplica os efeitos AoJogar e vai para o descarte do dono */
    void jogar(Partida& partida, Jogador& dono, const Alvo& alvo) override;

    /* Feitico com alvo so pode ser jogado com um alvo valido (RN21) */
    bool podeSerJogada(const Partida& partida, const Jogador& dono, const Alvo& alvo) const override;

    TipoCarta tipo() const override;
    std::string descricaoTipo() const override;
    Carta* clonar() const override;

    // ------------------- CONSULTA --- //

    /* true se algum efeito do feitico exige escolher alvo */
    // Nome proprio: um precisaDeAlvo() aqui esconderia o Carta::precisaDeAlvo(Gatilho) da classe base
    bool precisaDeAlvoAoJogar() const;
};

#endif // FEITICO_H
