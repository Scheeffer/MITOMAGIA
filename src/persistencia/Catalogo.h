#ifndef CATALOGO_H
#define CATALOGO_H

#include "modelo/Enumeracoes.h"
#include "modelo/Heroi.h"

#include <string>
#include <vector>

class Carta;
class GeradorAleatorio;
class Jogador;

// ------------------- CATALOGO --- //
// Guarda os modelos de todas as cartas e os herois disponiveis.
// Composicao: e dono dos modelos (delete no destrutor). Os decks recebem
// COPIAS via clonar(), e cada copia passa a pertencer ao Jogador.
// Etapa 1: preenchido por codigo (adicionarModelo/adicionarHeroi).
// Etapa 2: carregar() le cartas.txt e herois.txt usando os mesmos metodos.

class Catalogo
{
public:
    // ------------------- CICLO DE VIDA --- //

    Catalogo();

    /* Libera os modelos das cartas */
    ~Catalogo();

    // ------------------- PREENCHIMENTO --- //

    /* Assume a posse do modelo */
    void adicionarModelo(Carta* modelo);

    void adicionarHeroi(const Heroi& heroi);

    // ------------------- USO NA PARTIDA --- //

    /* Entrega ao jogador copias de 5 cartas neutras + 5 da classe do heroi (RN02) */
    void montarDeck(Jogador& jogador, ClasseHeroi classe) const;

    /* Heroi pelo nome do personagem; se nao existir, o primeiro do catalogo */
    Heroi heroiPorNome(const std::string& personagem) const;

    /* Heroi sorteado entre todos os personagens (RN01) */
    Heroi heroiAleatorio(GeradorAleatorio& gerador) const;

    // ------------------- CONSULTA --- //

    int quantidadeModelos() const;
    const Carta* modeloEm(int indice) const;
    int quantidadeHerois() const;
    const Heroi& heroiEm(int indice) const;

private:
    /* Nao copiavel: duas copias fariam delete dos mesmos modelos (declarados e nao implementados) */
    Catalogo(const Catalogo& outro);
    Catalogo& operator=(const Catalogo& outro);

    const int CARTAS_NEUTRAS_POR_DECK = 5;
    const int CARTAS_DA_CLASSE_POR_DECK = 5;

    std::vector<Carta*> modelos;
    std::vector<Heroi> herois;

    /* Classe de carta que corresponde a classe do heroi */
    ClasseCarta classeDasCartas(ClasseHeroi classe) const;

    /* Heroi devolvido quando o catalogo esta vazio (vida 0) */
    Heroi heroiVazio() const;
};

#endif // CATALOGO_H
