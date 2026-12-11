#ifndef ENUMERACOES_H
#define ENUMERACOES_H

#include <string>

// ------------------- ENUMERACOES DO MODELO --- //
// Conjuntos fechados de valores usados pelas regras (secao 5 da MODELAGEM_UML.md).
// enum class evita numeros e textos magicos e nao converte sozinho para int.

// ------------------- HEROIS E CARTAS --- //

/* Classe do heroi: define vida, escudo e poder (dados vindos de herois.txt) */
enum class ClasseHeroi
{
    Deus,
    Semideus,
    Tita
};

/* A que classe a carta pertence; cartas neutras entram em qualquer deck */
enum class ClasseCarta
{
    Neutra,
    Deus,
    Semideus,
    Tita
};

/* Tipo concreto da carta, usado na leitura do arquivo e na exibicao */
enum class TipoCarta
{
    Criatura,
    Feitico
};

/* Categoria da criatura: muda apenas o visual e o balanceamento (DP02) */
enum class CategoriaCriatura
{
    Monstro,
    Lacaio
};

// ------------------- EFEITOS --- //

/* Qual efeito aplicar (secao 5.5 do documento de projeto) */
enum class TipoEfeito
{
    Dano,
    Cura,
    ComprarCarta,
    GanharDracmas,
    Buff,
    AumentarRenda,
    RoubarDracmas,
    ReduzirRenda
};

/* Momento em que o efeito dispara */
enum class Gatilho
{
    AoJogar,
    AoEntrarEmCampo,
    AoMorrer,
    EnquantoNaMesa
};

/* Quem recebe o efeito; CriaturaEscolhida e CriaturaAliada servem a T3, D4 e S2 */
enum class TipoAlvo
{
    Escolhido,
    CriaturaEscolhida,
    CriaturaAliada,
    ProprioHeroi,
    HeroiInimigo,
    Nenhum
};

// ------------------- PARTIDA --- //

/* Estado final da partida, sempre do ponto de vista do jogador humano */
enum class ResultadoPartida
{
    EmAndamento,
    Vitoria,
    Derrota
};

/* O que mudou num heroi ou numa criatura durante uma acao; a tela mostra um balao por evento.
   Um tipo novo (ex.: escudo ganho) e um valor a mais aqui e um caso a mais nos switch */
enum class TipoEventoBatalha
{
    DanoVida,
    DanoEscudo,
    Cura,
    Bonus,
    ProtecaoPerdida
};

// ------------------- CONVERSAO PARA TEXTO (SOBRECARGA) --- //
// Nome de cada valor como aparece nos arquivos .txt: igual ao identificador
// do enum (ex.: ClasseHeroi::Tita -> "Tita").

std::string paraTexto(ClasseHeroi valor);
std::string paraTexto(ClasseCarta valor);
std::string paraTexto(TipoCarta valor);
std::string paraTexto(CategoriaCriatura valor);
std::string paraTexto(TipoEfeito valor);
std::string paraTexto(Gatilho valor);
std::string paraTexto(TipoAlvo valor);
std::string paraTexto(ResultadoPartida valor);
std::string paraTexto(TipoEventoBatalha valor);

// ------------------- CONVERSAO DE TEXTO (SOBRECARGA) --- //
// Le o valor a partir do texto do arquivo; false se o texto nao corresponde
// a nenhum valor (a saida fica como estava).

bool deTexto(const std::string& texto, ClasseHeroi& saida);
bool deTexto(const std::string& texto, ClasseCarta& saida);
bool deTexto(const std::string& texto, TipoCarta& saida);
bool deTexto(const std::string& texto, CategoriaCriatura& saida);
bool deTexto(const std::string& texto, TipoEfeito& saida);
bool deTexto(const std::string& texto, Gatilho& saida);
bool deTexto(const std::string& texto, TipoAlvo& saida);
bool deTexto(const std::string& texto, ResultadoPartida& saida);

#endif // ENUMERACOES_H
