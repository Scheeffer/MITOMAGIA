#ifndef HISTORICO_H
#define HISTORICO_H

#include "RegistroPartida.h"

#include <string>
#include <vector>

// ------------------- HISTORICO --- //
// Partidas anteriores (historico.txt) e as estatisticas calculadas a partir delas
// (RF15). Composicao: os registros sao valores dentro do vector.

class Historico
{
public:
    // ------------------- REGISTROS --- //

    /* Acrescenta uma partida terminada (registros invalidos sao recusados) */
    void registrar(const RegistroPartida& registro);

    // ------------------- ARQUIVO --- //

    /* Grava todos os registros, um por linha; false se o arquivo nao abrir */
    bool salvar(const std::string& caminho) const;

    /* Testa se da para gravar, sem mudar o conteudo; cria o arquivo vazio se ele nao existir */
    bool podeGravar(const std::string& caminho) const;

    /* Troca os registros pelos do arquivo; false se nao abrir (ex.: primeira execucao) */
    bool carregar(const std::string& caminho);

    // ------------------- ESTATISTICAS (SOBRECARGA) --- //

    /* Vitorias e derrotas do jogador com herois de uma classe */
    int vitorias(ClasseHeroi classe) const;
    int derrotas(ClasseHeroi classe) const;

    /* Vitorias e derrotas do jogador com um personagem especifico */
    int vitorias(const std::string& personagem) const;
    int derrotas(const std::string& personagem) const;

    // ------------------- CONSULTA --- //

    int quantidade() const;
    const RegistroPartida& registroEm(int indice) const;

private:
    std::vector<RegistroPartida> registros;
};

#endif // HISTORICO_H
