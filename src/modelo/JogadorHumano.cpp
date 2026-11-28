#include "JogadorHumano.h"

// ------------------- CONSTRUTOR --- //

JogadorHumano::JogadorHumano(const std::string& nome, const Heroi& heroi)
    : Jogador(nome, heroi)
{
}

// ------------------- DECISOES --- //

/* Parametro sem nome: nao e usado (evita o aviso de parametro nao usado) */
bool JogadorHumano::executarProximaAcao(Partida&)
{
    return false;
}

void JogadorHumano::fazerMulligan(Partida&)
{
}

bool JogadorHumano::controladoPorIA() const
{
    return false;
}
