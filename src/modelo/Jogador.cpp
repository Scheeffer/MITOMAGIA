#include "Jogador.h"

#include "Carta.h"
#include "GeradorAleatorio.h"

// ------------------- CICLO DE VIDA --- //

Jogador::Jogador(const std::string& nome, const Heroi& heroi)
    : nome(nome),
      heroi(heroi),
      tesouro(),
      deck(SEM_LIMITE),
      mao(LIMITE_MAO),
      descarte(SEM_LIMITE),
      mesa(),
      danoCausado(0),
      cartasJogadas(0)
{
}

/* Cada carta foi criada com new (clonar) e entregue a este jogador: delete de todas */
Jogador::~Jogador()
{
    // As zonas ficam com ponteiros soltos, mas morrem junto com o jogador sem usa-los
    for (int i = 0; i < static_cast<int>(cartas.size()); i++) {
        delete cartas[i];
    }
}

// ------------------- CARTAS --- //

void Jogador::receberCarta(Carta* carta)
{
    if (carta == nullptr) {
        return;
    }
    cartas.push_back(carta);
    deck.adicionar(carta);
}

void Jogador::comprarCarta(GeradorAleatorio& gerador)
{
    if (precisaRefazerDeck()) {
        descarte.transferirTudoPara(deck);
        deck.embaralhar(gerador);
    }
    Carta* carta = deck.retirarTopo();
    if (carta == nullptr) {
        return;
    }
    if (!mao.adicionar(carta)) {
        descarte.adicionar(carta);
    }
}

bool Jogador::precisaRefazerDeck() const
{
    return deck.estaVazia() && !descarte.estaVazia();
}

bool Jogador::estaDerrotado() const
{
    return !heroi.estaVivo();
}

// ------------------- ESTATISTICAS (RESUMO DA PARTIDA) --- //

void Jogador::registrarDanoCausado(int dano)
{
    if (dano > 0) {
        danoCausado += dano;
    }
}

void Jogador::registrarCartaJogada()
{
    cartasJogadas++;
}

int Jogador::getDanoCausado() const
{
    return danoCausado;
}

int Jogador::getCartasJogadas() const
{
    return cartasJogadas;
}

// ------------------- CONSULTA --- //

const std::string& Jogador::getNome() const
{
    return nome;
}

Heroi& Jogador::getHeroi()
{
    return heroi;
}

const Heroi& Jogador::getHeroi() const
{
    return heroi;
}

Tesouro& Jogador::getTesouro()
{
    return tesouro;
}

const Tesouro& Jogador::getTesouro() const
{
    return tesouro;
}

PilhaDeCartas& Jogador::getDeck()
{
    return deck;
}

const PilhaDeCartas& Jogador::getDeck() const
{
    return deck;
}

PilhaDeCartas& Jogador::getMao()
{
    return mao;
}

const PilhaDeCartas& Jogador::getMao() const
{
    return mao;
}

PilhaDeCartas& Jogador::getDescarte()
{
    return descarte;
}

const PilhaDeCartas& Jogador::getDescarte() const
{
    return descarte;
}

Mesa& Jogador::getMesa()
{
    return mesa;
}

const Mesa& Jogador::getMesa() const
{
    return mesa;
}

int Jogador::quantidadeCartas() const
{
    return static_cast<int>(cartas.size());
}
