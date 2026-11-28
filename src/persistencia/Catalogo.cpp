#include "Catalogo.h"

#include "modelo/Carta.h"
#include "modelo/GeradorAleatorio.h"
#include "modelo/Jogador.h"

// ------------------- CICLO DE VIDA --- //

Catalogo::Catalogo()
{
}

Catalogo::~Catalogo()
{
    for (int i = 0; i < quantidadeModelos(); i++) {
        delete modelos[i];
    }
}

// ------------------- PREENCHIMENTO --- //

void Catalogo::adicionarModelo(Carta* modelo)
{
    if (modelo != nullptr) {
        modelos.push_back(modelo);
    }
}

void Catalogo::adicionarHeroi(const Heroi& heroi)
{
    herois.push_back(heroi);
}

// ------------------- USO NA PARTIDA --- //

/* clonar() devolve uma carta nova (new); receberCarta() passa a posse ao jogador */
void Catalogo::montarDeck(Jogador& jogador, ClasseHeroi classe) const
{
    ClasseCarta classeDoDeck = classeDasCartas(classe);
    int neutras = 0;
    int daClasse = 0;
    for (int i = 0; i < quantidadeModelos(); i++) {
        const Carta* modelo = modelos[i];
        if (modelo->getClasse() == ClasseCarta::Neutra && neutras < CARTAS_NEUTRAS_POR_DECK) {
            jogador.receberCarta(modelo->clonar());
            neutras++;
        } else if (modelo->getClasse() == classeDoDeck && daClasse < CARTAS_DA_CLASSE_POR_DECK) {
            jogador.receberCarta(modelo->clonar());
            daClasse++;
        }
    }
}

Heroi Catalogo::heroiPorNome(const std::string& personagem) const
{
    for (int i = 0; i < quantidadeHerois(); i++) {
        if (herois[i].getPersonagem() == personagem) {
            return herois[i];
        }
    }
    if (herois.empty()) {
        return heroiVazio();
    }
    return herois[0];
}

Heroi Catalogo::heroiAleatorio(GeradorAleatorio& gerador) const
{
    if (herois.empty()) {
        return heroiVazio();
    }
    return herois[gerador.inteiro(0, quantidadeHerois() - 1)];
}

// ------------------- CONSULTA --- //

int Catalogo::quantidadeModelos() const
{
    return static_cast<int>(modelos.size());
}

const Carta* Catalogo::modeloEm(int indice) const
{
    if (indice < 0 || indice >= quantidadeModelos()) {
        return nullptr;
    }
    return modelos[indice];
}

int Catalogo::quantidadeHerois() const
{
    return static_cast<int>(herois.size());
}

/* Chamar so com indice valido (0 a quantidadeHerois() - 1) */
const Heroi& Catalogo::heroiEm(int indice) const
{
    return herois[indice];
}

// ------------------- AUXILIARES --- //

ClasseCarta Catalogo::classeDasCartas(ClasseHeroi classe) const
{
    switch (classe) {
    case ClasseHeroi::Deus:
        return ClasseCarta::Deus;
    case ClasseHeroi::Semideus:
        return ClasseCarta::Semideus;
    case ClasseHeroi::Tita:
        return ClasseCarta::Tita;
    }
    return ClasseCarta::Neutra;
}

Heroi Catalogo::heroiVazio() const
{
    return Heroi("", ClasseHeroi::Deus, 0, 0, 0, 0);
}
