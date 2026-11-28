#ifndef JOGADORHUMANO_H
#define JOGADORHUMANO_H

#include "Jogador.h"

// ------------------- JOGADOR HUMANO --- //
// Lado controlado pela interface: as acoes chegam pelos cliques, que chamam
// os metodos publicos da Partida. Por isso as decisoes aqui nao fazem nada.

class JogadorHumano : public Jogador
{
public:
    JogadorHumano(const std::string& nome, const Heroi& heroi);

    /* As acoes do humano vem dos cliques: sempre false */
    bool executarProximaAcao(Partida& partida) override;

    /* A troca e escolhida na TelaMulligan */
    void fazerMulligan(Partida& partida) override;

    bool controladoPorIA() const override;
};

#endif // JOGADORHUMANO_H
