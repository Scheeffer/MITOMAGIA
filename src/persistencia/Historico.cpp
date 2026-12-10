#include "Historico.h"

#include "Campos.h"

#include <fstream>

// ------------------- REGISTROS --- //

void Historico::registrar(const RegistroPartida& registro)
{
    if (registro.ehValido()) {
        registros.push_back(registro);
    }
}

// ------------------- ARQUIVO --- //

/* Usa o operator<< do RegistroPartida para escrever cada linha */
bool Historico::salvar(const std::string& caminho) const
{
    std::ofstream arquivo(caminho);
    if (!arquivo.is_open()) {
        return false;
    }
    for (int i = 0; i < quantidade(); i++) {
        arquivo << registros[i] << '\n';
    }
    return true;
}

/* std::ios::app abre para acrescentar no fim: o que ja esta gravado nao se perde */
bool Historico::podeGravar(const std::string& caminho) const
{
    std::ofstream arquivo(caminho, std::ios::app);
    return arquivo.is_open();
}

bool Historico::carregar(const std::string& caminho)
{
    std::vector<std::string> linhas;
    if (!lerLinhasDoArquivo(caminho, linhas)) {
        return false;
    }
    registros.clear();
    for (int i = 0; i < static_cast<int>(linhas.size()); i++) {
        if (linhaIgnoravel(linhas[i])) {
            continue;
        }
        RegistroPartida registro(linhas[i]);
        if (registro.ehValido()) {
            registros.push_back(registro);
        } else {
            avisarLinhaIgnorada(caminho, i + 1, "registro de partida mal formado");
        }
    }
    return true;
}

// ------------------- ESTATISTICAS (SOBRECARGA) --- //

int Historico::vitorias(ClasseHeroi classe) const
{
    int total = 0;
    for (int i = 0; i < quantidade(); i++) {
        if (registros[i].getClasseJogador() == classe && registros[i].getResultado() == ResultadoPartida::Vitoria) {
            total++;
        }
    }
    return total;
}

int Historico::derrotas(ClasseHeroi classe) const
{
    int total = 0;
    for (int i = 0; i < quantidade(); i++) {
        if (registros[i].getClasseJogador() == classe && registros[i].getResultado() == ResultadoPartida::Derrota) {
            total++;
        }
    }
    return total;
}

int Historico::vitorias(const std::string& personagem) const
{
    int total = 0;
    for (int i = 0; i < quantidade(); i++) {
        if (registros[i].getHeroiJogador() == personagem
            && registros[i].getResultado() == ResultadoPartida::Vitoria) {
            total++;
        }
    }
    return total;
}

int Historico::derrotas(const std::string& personagem) const
{
    int total = 0;
    for (int i = 0; i < quantidade(); i++) {
        if (registros[i].getHeroiJogador() == personagem
            && registros[i].getResultado() == ResultadoPartida::Derrota) {
            total++;
        }
    }
    return total;
}

// ------------------- CONSULTA --- //

int Historico::quantidade() const
{
    return static_cast<int>(registros.size());
}

/* Chamar so com indice valido (0 a quantidade() - 1) */
const RegistroPartida& Historico::registroEm(int indice) const
{
    return registros[indice];
}
