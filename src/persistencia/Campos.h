#ifndef CAMPOS_H
#define CAMPOS_H

#include <string>
#include <vector>

// ------------------- LEITURA DE CAMPOS --- //
// Funcoes livres usadas por toda a persistencia para quebrar e validar as linhas
// dos arquivos .txt (uma linha por registro, campos separados por ';').
// Nao e uma classe: nao ha estado, so transformacoes de texto.

// ------------------- CONSTANTES --- //

const char SEPARADOR_CAMPOS = ';';
const char SEPARADOR_LISTA = ',';
const char SEPARADOR_EFEITOS = '|';
const char SEPARADOR_PARTES_EFEITO = ':';
const char INICIO_COMENTARIO = '#';
const char* const CAMPO_VAZIO = "-";

// ------------------- FUNCOES --- //

/* Quebra o texto no separador e tira os espacos das pontas de cada campo */
std::vector<std::string> separarCampos(const std::string& texto, char separador);

/* Tira espacos, tabulacoes e '\r' (fim de linha do Windows) das pontas */
std::string limparEspacos(const std::string& texto);

/* Tira a marca BOM do UTF-8, que alguns editores gravam no inicio do arquivo */
std::string removerMarcaUtf8(const std::string& texto);

/* Linha vazia ou comecando com '#': nao e um registro */
bool linhaIgnoravel(const std::string& linha);

/* Converte so texto inteiro valido: std::stoi lancaria excecao, e o projeto nao usa try/catch */
bool lerInteiro(const std::string& texto, int& saida);

/* Le todas as linhas do arquivo; false se o arquivo nao abrir (is_open) */
bool lerLinhasDoArquivo(const std::string& caminho, std::vector<std::string>& linhas);

/* Registra no console (std::cerr) uma linha ignorada e o motivo; a leitura continua */
void avisarLinhaIgnorada(const std::string& arquivo, int numeroLinha, const std::string& motivo);

#endif // CAMPOS_H
