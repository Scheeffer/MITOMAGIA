#include "Opcoes.h"

#include "Campos.h"

#include <fstream>
#include <vector>

// ------------------- CONSTANTES --- //

const char* const CHAVE_PAUSA_IA = "pausaIA";
const char* const CHAVE_RELOGIO_LIGADO = "relogioLigado";
const int VALOR_LIGADO = 1;
const int VALOR_DESLIGADO = 0;
const int COLUNAS_OPCAO = 2;

// ------------------- CONSTRUTOR --- //

Opcoes::Opcoes()
    : pausaIA(PAUSA_IA_PADRAO),
      relogioLigado(RELOGIO_LIGADO_PADRAO)
{
}

// ------------------- ARQUIVO --- //

/* Uma chave que falta (opcoes.txt antigo) mantem o valor padrao */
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
        bool formatoValido = static_cast<int>(campos.size()) == COLUNAS_OPCAO && lerInteiro(campos[1], valor);
        if (formatoValido && campos[0] == CHAVE_PAUSA_IA) {
            setPausaIA(valor);
        } else if (formatoValido && campos[0] == CHAVE_RELOGIO_LIGADO
                   && (valor == VALOR_LIGADO || valor == VALOR_DESLIGADO)) {
            setRelogioLigado(valor == VALOR_LIGADO);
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
    arquivo << CHAVE_RELOGIO_LIGADO << SEPARADOR_CAMPOS << (relogioLigado ? VALOR_LIGADO : VALOR_DESLIGADO) << '\n';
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

// ------------------- RELOGIO DO TURNO --- //

bool Opcoes::getRelogioLigado() const
{
    return relogioLigado;
}

void Opcoes::setRelogioLigado(bool ligado)
{
    relogioLigado = ligado;
}
