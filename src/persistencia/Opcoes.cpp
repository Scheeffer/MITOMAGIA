#include "Opcoes.h"

#include "Campos.h"

#include <fstream>
#include <vector>

// ------------------- CONSTANTES --- //

const char* const CHAVE_PAUSA_IA = "pausaIA";
const int COLUNAS_OPCAO = 2;

// ------------------- CONSTRUTOR --- //

Opcoes::Opcoes()
    : pausaIA(PAUSA_IA_PADRAO)
{
}

// ------------------- ARQUIVO --- //

bool Opcoes::carregar(const std::string& caminho)
{
    std::vector<std::string> linhas;
    if (!lerLinhasDoArquivo(caminho, linhas)) {
        return false;
    }
    for (int i = 0; i < static_cast<int>(linhas.size()); i++) {
        if (linhaIgnoravel(linhas[i])) {
            continue;
        }
        std::vector<std::string> campos = separarCampos(linhas[i], SEPARADOR_CAMPOS);
        int valor = 0;
        if (static_cast<int>(campos.size()) == COLUNAS_OPCAO && campos[0] == CHAVE_PAUSA_IA
            && lerInteiro(campos[1], valor)) {
            setPausaIA(valor);
        } else {
            avisarLinhaIgnorada(caminho, i + 1, "opcao desconhecida ou valor invalido");
        }
    }
    return true;
}

bool Opcoes::salvar(const std::string& caminho) const
{
    std::ofstream arquivo(caminho);
    if (!arquivo.is_open()) {
        return false;
    }
    arquivo << "# Preferencias do MITOMAGIA (chave;valor)" << '\n';
    arquivo << CHAVE_PAUSA_IA << SEPARADOR_CAMPOS << pausaIA << '\n';
    return true;
}

// ------------------- PAUSA DA IA --- //

int Opcoes::getPausaIA() const
{
    return pausaIA;
}

void Opcoes::setPausaIA(int milissegundos)
{
    pausaIA = milissegundos;
    if (pausaIA < PAUSA_IA_MINIMA) {
        pausaIA = PAUSA_IA_MINIMA;
    }
    if (pausaIA > PAUSA_IA_MAXIMA) {
        pausaIA = PAUSA_IA_MAXIMA;
    }
}

int Opcoes::getPausaIAMinima() const
{
    return PAUSA_IA_MINIMA;
}

int Opcoes::getPausaIAMaxima() const
{
    return PAUSA_IA_MAXIMA;
}
