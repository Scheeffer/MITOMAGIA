#ifndef ENUMERACOES_H
#define ENUMERACOES_H

// ------------------- ENUMERACOES DO MODELO --- //
// Conjuntos fechados de valores usados pelas regras (secao 4 da MODELAGEM_UML.md).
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

/* Quem recebe o efeito. CriaturaEscolhida e CriaturaAliada foram acrescentados
   a UML para as cartas que restringem o alvo (T3, D4 e S2) */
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

#endif // ENUMERACOES_H
