#include "Feitico.h"

#include "Alvo.h"
#include "Jogador.h"
#include "PilhaDeCartas.h"

// ------------------- CONSTRUTOR --- //

Feitico::Feitico(const std::string& id, const std::string& nome, int custo, ClasseCarta classe,
                 const std::string& caminhoArte)
    : Carta(id, nome, custo, classe, caminhoArte)
{
}

// ------------------- COMPORTAMENTO POLIMORFICO --- //

/* Os efeitos vem antes do descarte: se um deles reembaralhar o descarte, o feitico nao vai junto */
void Feitico::jogar(Partida& partida, Jogador& dono, const Alvo& alvo)
{
    const std::vector<Efeito>& efeitos = getEfeitos();
    for (int i = 0; i < static_cast<int>(efeitos.size()); i++) {
        if (efeitos[i].getGatilho() == Gatilho::AoJogar) {
            efeitos[i].aplicar(partida, dono, alvo);
        }
    }
    dono.getDescarte().adicionar(this);
}

bool Feitico::podeSerJogada(const Partida& partida, const Jogador& dono, const Alvo& alvo) const
{
    const std::vector<Efeito>& efeitos = getEfeitos();
    for (int i = 0; i < static_cast<int>(efeitos.size()); i++) {
        if (efeitos[i].precisaDeAlvo() && !efeitos[i].alvoEhValido(partida, dono, alvo)) {
            return false;
        }
    }
    return true;
}

TipoCarta Feitico::tipo() const
{
    return TipoCarta::Feitico;
}

std::string Feitico::descricaoTipo() const
{
    return "Feitiço";
}

Carta* Feitico::clonar() const
{
    return new Feitico(*this);
}

// ------------------- CONSULTA --- //

bool Feitico::precisaDeAlvoAoJogar() const
{
    return Carta::precisaDeAlvo(Gatilho::AoJogar);
}
