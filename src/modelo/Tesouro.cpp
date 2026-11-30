#include "Tesouro.h"

// ------------------- CONSTANTES --- //

const char* const MOEDA_SINGULAR = "Dracma";
const char* const MOEDA_PLURAL = "Dracmas";

// ------------------- CONSTRUTOR --- //

/* A renda comeca em 0: o primeiro iniciarTurno() a leva para 1 (RN10) */
Tesouro::Tesouro()
    : estoque(0),
      renda(0)
{
}

// ------------------- TURNO --- //

/* Os modificadores sao descontados depois de receber: "por N turnos" vale N rendas */
void Tesouro::iniciarTurno()
{
    if (renda < RENDA_MAXIMA) {
        renda++;
    }
    receber(rendaEfetiva());

    for (int i = static_cast<int>(modificadores.size()) - 1; i >= 0; i--) {
        if (modificadores[i].passarTurno()) {
            modificadores.erase(modificadores.begin() + i);
        }
    }
}

// ------------------- DRACMAS --- //

bool Tesouro::pagar(int valor)
{
    if (valor < 0 || valor > estoque) {
        return false;
    }
    estoque -= valor;
    return true;
}

void Tesouro::receber(int valor)
{
    if (valor <= 0) {
        return;
    }
    estoque += valor;
    if (estoque > ESTOQUE_MAXIMO) {
        estoque = ESTOQUE_MAXIMO;
    }
}

int Tesouro::retirar(int valor)
{
    if (valor <= 0) {
        return 0;
    }
    int retirado = valor;
    if (retirado > estoque) {
        retirado = estoque;
    }
    estoque -= retirado;
    return retirado;
}

// ------------------- MODIFICADORES DE RENDA --- //

void Tesouro::adicionarModificador(const ModificadorRenda& modificador)
{
    modificadores.push_back(modificador);
}

/* Percorre de tras para frente para poder apagar sem pular elementos */
void Tesouro::removerModificadoresDe(const Criatura* origem)
{
    if (origem == nullptr) {
        return;
    }
    for (int i = static_cast<int>(modificadores.size()) - 1; i >= 0; i--) {
        if (modificadores[i].getOrigem() == origem) {
            modificadores.erase(modificadores.begin() + i);
        }
    }
}

int Tesouro::rendaEfetiva() const
{
    int total = renda;
    for (int i = 0; i < static_cast<int>(modificadores.size()); i++) {
        total += modificadores[i].getValor();
    }
    if (total < RENDA_MINIMA) {
        total = RENDA_MINIMA;
    }
    if (total > RENDA_MAXIMA) {
        total = RENDA_MAXIMA;
    }
    return total;
}

// ------------------- CONSULTA --- //

int Tesouro::getEstoque() const
{
    return estoque;
}

int Tesouro::getRenda() const
{
    return renda;
}

const std::vector<ModificadorRenda>& Tesouro::getModificadores() const
{
    return modificadores;
}

// ------------------- TEXTO DA MOEDA (FUNCAO LIVRE) --- //

/* So 1 fica no singular; 0 e os demais vao no plural, como no portugues */
std::string textoDracmas(int quantidade)
{
    return std::to_string(quantidade) + " " + (quantidade == 1 ? MOEDA_SINGULAR : MOEDA_PLURAL);
}
