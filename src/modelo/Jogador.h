#ifndef JOGADOR_H
#define JOGADOR_H

#include "Heroi.h"
#include "Mesa.h"
#include "PilhaDeCartas.h"
#include "Tesouro.h"

#include <string>
#include <vector>

class Carta;
class GeradorAleatorio;
class Partida;

// ------------------- JOGADOR (ABSTRATA) --- //
// Estado de um lado da mesa: heroi, Dracmas e as quatro zonas de cartas.
// E o UNICO dono das suas cartas (DP01): recebe as copias do catalogo e faz
// delete de todas no destrutor. Deck, mao, descarte e mesa so guardam ponteiros,
// por isso mover uma carta de zona nunca cria nem destroi objetos.
// As subclasses mudam so a forma de decidir: cliques (humano) ou regras (IA).

class Jogador
{
public:
    // ------------------- CICLO DE VIDA --- //

    Jogador(const std::string& nome, const Heroi& heroi);

    /* Virtual: a Partida faz delete por ponteiro de Jogador. Libera todas as cartas */
    virtual ~Jogador();

    // ------------------- CARTAS --- //

    /* Assume a posse da carta e a coloca no deck */
    void receberCarta(Carta* carta);

    /* Compra do topo; deck vazio recebe o descarte embaralhado (RN31); mao cheia descarta (RN28) */
    void comprarCarta(GeradorAleatorio& gerador);

    /* Deck vazio e descarte com cartas: a proxima compra refaz o deck com o descarte (RN31) */
    bool precisaRefazerDeck() const;

    /* Perde quem tiver a vida do heroi zerada (RN08) */
    bool estaDerrotado() const;

    // ------------------- DECISOES (POLIMORFISMO) --- //

    /* Executa UMA acao do turno; false quando nao ha mais nada a fazer (DP05) */
    virtual bool executarProximaAcao(Partida& partida) = 0;

    /* Decide quais cartas da mao inicial trocar */
    virtual void fazerMulligan(Partida& partida) = 0;

    virtual bool controladoPorIA() const = 0;

    // ------------------- ESTATISTICAS (RESUMO DA PARTIDA) --- //

    void registrarDanoCausado(int dano);
    void registrarCartaJogada();
    int getDanoCausado() const;
    int getCartasJogadas() const;

    // ------------------- CONSULTA --- //

    const std::string& getNome() const;
    Heroi& getHeroi();
    const Heroi& getHeroi() const;
    Tesouro& getTesouro();
    const Tesouro& getTesouro() const;
    PilhaDeCartas& getDeck();
    const PilhaDeCartas& getDeck() const;
    PilhaDeCartas& getMao();
    const PilhaDeCartas& getMao() const;
    PilhaDeCartas& getDescarte();
    const PilhaDeCartas& getDescarte() const;
    Mesa& getMesa();
    const Mesa& getMesa() const;

    /* Quantas cartas este jogador possui (em todas as zonas) */
    int quantidadeCartas() const;

private:
    /* Nao copiavel: duas copias fariam delete das mesmas cartas (declarados e nao implementados) */
    Jogador(const Jogador& outro);
    Jogador& operator=(const Jogador& outro);

    const int LIMITE_MAO = 10;

    std::string nome;
    Heroi heroi;
    Tesouro tesouro;
    PilhaDeCartas deck;
    PilhaDeCartas mao;
    PilhaDeCartas descarte;
    Mesa mesa;
    std::vector<Carta*> cartas;
    int danoCausado;
    int cartasJogadas;
};

#endif // JOGADOR_H
