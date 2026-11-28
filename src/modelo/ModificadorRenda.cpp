#include "ModificadorRenda.h"

// ------------------- CONSTANTES --- //

// Valor de turnosRestantes que indica "enquanto na mesa" (sem contagem de turnos).
const int TURNOS_ENQUANTO_NA_MESA = -1;

// ------------------- CONSTRUTORES (SOBRECARGA) --- //

ModificadorRenda::ModificadorRenda(int valor, int turnos)
    : valor(valor),
      turnosRestantes(turnos),
      origem(nullptr)
{
}

ModificadorRenda::ModificadorRenda(int valor, const Criatura* origem)
    : valor(valor),
      turnosRestantes(TURNOS_ENQUANTO_NA_MESA),
      origem(origem)
{
}

// ------------------- REGRAS --- //

/* So o modificador por turnos expira sozinho; o de mesa sai quando a criatura morre */
bool ModificadorRenda::passarTurno()
{
    if (ehEnquantoNaMesa()) {
        return false;
    }
    turnosRestantes--;
    return turnosRestantes <= 0;
}

bool ModificadorRenda::ehEnquantoNaMesa() const
{
    return origem != nullptr;
}

// ------------------- CONSULTA --- //

int ModificadorRenda::getValor() const
{
    return valor;
}

int ModificadorRenda::getTurnosRestantes() const
{
    return turnosRestantes;
}

const Criatura* ModificadorRenda::getOrigem() const
{
    return origem;
}
