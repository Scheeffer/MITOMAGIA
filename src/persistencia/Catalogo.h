#ifndef CATALOGO_H
#define CATALOGO_H

#include "modelo/Efeito.h"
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
// carregar() le cartas.txt e herois.txt (formato em dados/FORMATO.md) e usa
// adicionarModelo()/adicionarHeroi(), os mesmos metodos que os testes usam.

class Catalogo
{
public:
    // ------------------- CICLO DE VIDA --- //

    Catalogo();

    /* Libera os modelos das cartas */
    ~Catalogo();

    // ------------------- LEITURA DOS ARQUIVOS --- //

    /* Le cartas e herois; false se um arquivo nao abrir; linha invalida e avisada e ignorada */
    bool carregar(const std::string& arquivoCartas, const std::string& arquivoHerois);

    // ------------------- PREENCHIMENTO --- //

    /* Assume a posse do modelo */
    void adicionarModelo(Carta* modelo);

    void adicionarHeroi(const Heroi& heroi);

    // ------------------- USO NA PARTIDA --- //

    /* Entrega ao jogador copias das cartas do deck: 10 neutras + 10 da classe do heroi (RN02) */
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

    // Limites do deck (RN02): metade neutra, metade da classe
    const int TAMANHO_DECK = 20;
    const int CARTAS_NEUTRAS_POR_DECK = 10;
    const int CARTAS_DA_CLASSE_POR_DECK = TAMANHO_DECK - CARTAS_NEUTRAS_POR_DECK;

    std::vector<Carta*> modelos;
    std::vector<Heroi> herois;

    /* Classe de carta que corresponde a classe do heroi */
    ClasseCarta classeDasCartas(ClasseHeroi classe) const;

    /* Heroi devolvido quando o catalogo esta vazio (vida 0) */
    Heroi heroiVazio() const;

    // ------------------- LEITURA (AUXILIARES) --- //

    bool carregarCartas(const std::string& arquivo);
    bool carregarHerois(const std::string& arquivo);

    /* Monta uma carta a partir dos campos de uma linha; nullptr e o motivo se invalida */
    Carta* lerCarta(const std::vector<std::string>& campos, std::string& motivo) const;

    /* Le a lista de palavras-chave (ex.: "Provocar,Protecao" ou "-") */
    bool lerPalavrasChave(const std::string& campo, bool& provocar, bool& investida, bool& protecao,
                          std::string& motivo) const;

    /* Le a lista de efeitos (ex.: "AoJogar:Dano:4:Escolhido|AoJogar:ComprarCarta:1:Nenhum") */
    bool lerEfeitos(const std::string& campo, TipoCarta tipo, std::vector<Efeito>& efeitos,
                    std::string& motivo) const;

    /* Le um efeito "Gatilho:Tipo:valor:Alvo[:duracao]"; no Buff o valor e "ataque/vida" */
    bool lerEfeito(const std::string& texto, TipoCarta tipo, std::vector<Efeito>& efeitos,
                   std::string& motivo) const;

    /* Le uma linha "CLASSE;nome;vida;escudo;danoPoder;custoPoder" */
    bool lerClasse(const std::vector<std::string>& campos, std::vector<Heroi>& classes,
                   std::string& motivo) const;

    /* Le uma linha "PERSONAGEM;nome;classe" usando os numeros da classe */
    bool lerPersonagem(const std::vector<std::string>& campos, const std::vector<Heroi>& classes,
                       std::string& motivo);

    bool existeModelo(const std::string& id) const;
    bool existeHeroi(const std::string& personagem) const;
};

#endif // CATALOGO_H
