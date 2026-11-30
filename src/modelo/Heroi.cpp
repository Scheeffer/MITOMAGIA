#include "Heroi.h"

// ------------------- CONSTRUTOR --- //

Heroi::Heroi(const std::string& personagem, ClasseHeroi classe, int vida, int escudo,
             int danoPoder, int custoPoder)
    : personagem(personagem),
      classe(classe),
      vida(vida),
      vidaMaxima(vida),
      escudo(escudo),
      danoPoder(danoPoder),
      custoPoder(custoPoder),
      poderUsado(false)
{
}

// ------------------- REGRAS --- //

/* Primeiro gasta o escudo; so o que sobrar atinge a vida, que nao fica negativa */
int Heroi::receberDano(int dano)
{
    if (dano <= 0) {
        return 0;
    }
    int resistenciaAntes = escudo + vida;
    if (escudo >= dano) {
        escudo -= dano;
    } else {
        int restante = dano - escudo;
        escudo = 0;
        vida -= restante;
        if (vida < 0) {
            vida = 0;
        }
    }
    // O dano que passou da vida restante nao conta: o heroi so perdeu o que tinha
    return resistenciaAntes - (escudo + vida);
}

void Heroi::curar(int quantidade)
{
    if (quantidade <= 0 || !estaVivo()) {
        return;
    }
    vida += quantidade;
    if (vida > vidaMaxima) {
        vida = vidaMaxima;
    }
}

bool Heroi::podeUsarPoder(int dracmas) const
{
    return !poderUsado && dracmas >= custoPoder;
}

void Heroi::marcarPoderUsado()
{
    poderUsado = true;
}

void Heroi::novoTurno()
{
    poderUsado = false;
}

bool Heroi::estaVivo() const
{
    return vida > 0;
}

// ------------------- CONSULTA --- //

const std::string& Heroi::getPersonagem() const
{
    return personagem;
}

ClasseHeroi Heroi::getClasse() const
{
    return classe;
}

int Heroi::getVida() const
{
    return vida;
}

int Heroi::getVidaMaxima() const
{
    return vidaMaxima;
}

int Heroi::getEscudo() const
{
    return escudo;
}

int Heroi::getDanoPoder() const
{
    return danoPoder;
}

int Heroi::getCustoPoder() const
{
    return custoPoder;
}

bool Heroi::foiPoderUsado() const
{
    return poderUsado;
}
