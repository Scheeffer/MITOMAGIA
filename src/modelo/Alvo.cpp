#include "Alvo.h"

#include "Criatura.h"
#include "Heroi.h"

// ------------------- CONSTRUTORES (SOBRECARGA) --- //

Alvo::Alvo()
    : criatura(nullptr),
      heroi(nullptr)
{
}

Alvo::Alvo(Criatura& criatura)
    : criatura(&criatura),
      heroi(nullptr)
{
}

Alvo::Alvo(Heroi& heroi)
    : criatura(nullptr),
      heroi(&heroi)
{
}

// ------------------- ACOES SOBRE O ALVO --- //

int Alvo::receberDano(int dano) const
{
    if (criatura != nullptr) {
        return criatura->receberDano(dano);
    }
    if (heroi != nullptr) {
        return heroi->receberDano(dano);
    }
    return 0;
}

void Alvo::curar(int quantidade) const
{
    if (criatura != nullptr) {
        criatura->curar(quantidade);
    } else if (heroi != nullptr) {
        heroi->curar(quantidade);
    }
}

// ------------------- CONSULTA --- //

bool Alvo::ehCriatura() const
{
    return criatura != nullptr;
}

bool Alvo::ehHeroi() const
{
    return heroi != nullptr;
}

bool Alvo::ehValido() const
{
    return ehCriatura() || ehHeroi();
}

int Alvo::vidaAtual() const
{
    if (criatura != nullptr) {
        return criatura->getVida();
    }
    if (heroi != nullptr) {
        return heroi->getVida();
    }
    return 0;
}

int Alvo::escudoAtual() const
{
    if (heroi != nullptr) {
        return heroi->getEscudo();
    }
    return 0;
}

bool Alvo::estaProtegido() const
{
    return criatura != nullptr && criatura->estaProtegida();
}

std::string Alvo::descricao() const
{
    if (criatura != nullptr) {
        return criatura->getNome();
    }
    if (heroi != nullptr) {
        return heroi->getPersonagem();
    }
    return "nenhum alvo";
}

Criatura* Alvo::getCriatura() const
{
    return criatura;
}

Heroi* Alvo::getHeroi() const
{
    return heroi;
}
