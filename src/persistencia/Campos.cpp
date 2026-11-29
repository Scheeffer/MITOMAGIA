#include "Campos.h"

#include <fstream>
#include <iostream>
#include <sstream>

// ------------------- CONSTANTES --- //

// Maximo de digitos aceito: evita que std::stoi estoure o int (e lance excecao).
const int MAXIMO_DIGITOS = 6;

const char* const MARCA_UTF8 = "\xEF\xBB\xBF";

// ------------------- FUNCOES --- //

std::vector<std::string> separarCampos(const std::string& texto, char separador)
{
    std::vector<std::string> campos;
    std::stringstream fluxo(texto);
    std::string campo;
    while (std::getline(fluxo, campo, separador)) {
        campos.push_back(limparEspacos(campo));
    }
    // getline nao devolve o campo vazio depois de um separador final ("a;b;")
    if (!texto.empty() && texto[texto.size() - 1] == separador) {
        campos.push_back("");
    }
    return campos;
}

std::string limparEspacos(const std::string& texto)
{
    int inicio = 0;
    int fim = static_cast<int>(texto.size()) - 1;
    while (inicio <= fim && (texto[inicio] == ' ' || texto[inicio] == '\t' || texto[inicio] == '\r')) {
        inicio++;
    }
    while (fim >= inicio && (texto[fim] == ' ' || texto[fim] == '\t' || texto[fim] == '\r')) {
        fim--;
    }
    return texto.substr(inicio, fim - inicio + 1);
}

std::string removerMarcaUtf8(const std::string& texto)
{
    std::string marca(MARCA_UTF8);
    if (texto.compare(0, marca.size(), marca) == 0) {
        return texto.substr(marca.size());
    }
    return texto;
}

bool linhaIgnoravel(const std::string& linha)
{
    std::string limpa = limparEspacos(linha);
    return limpa.empty() || limpa[0] == INICIO_COMENTARIO;
}

/* Aceita um sinal de menos opcional seguido apenas de digitos */
bool lerInteiro(const std::string& texto, int& saida)
{
    std::string limpo = limparEspacos(texto);
    int inicio = (!limpo.empty() && limpo[0] == '-') ? 1 : 0;
    int digitos = static_cast<int>(limpo.size()) - inicio;
    if (digitos <= 0 || digitos > MAXIMO_DIGITOS) {
        return false;
    }
    for (int i = inicio; i < static_cast<int>(limpo.size()); i++) {
        if (limpo[i] < '0' || limpo[i] > '9') {
            return false;
        }
    }
    saida = std::stoi(limpo);
    return true;
}

/* A marca BOM, se existir, so pode estar no comeco da primeira linha */
bool lerLinhasDoArquivo(const std::string& caminho, std::vector<std::string>& linhas)
{
    std::ifstream arquivo(caminho);
    if (!arquivo.is_open()) {
        return false;
    }
    std::string linha;
    while (std::getline(arquivo, linha)) {
        if (linhas.empty()) {
            linha = removerMarcaUtf8(linha);
        }
        linhas.push_back(limparEspacos(linha));
    }
    return true;
}

void avisarLinhaIgnorada(const std::string& arquivo, int numeroLinha, const std::string& motivo)
{
    std::cerr << "[aviso] " << arquivo << ", linha " << numeroLinha << " ignorada: " << motivo << std::endl;
}
