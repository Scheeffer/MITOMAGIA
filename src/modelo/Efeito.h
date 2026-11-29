#ifndef EFEITO_H
#define EFEITO_H

#include "Atributos.h"
#include "Enumeracoes.h"

#include <ostream>
#include <string>

class Alvo;
class Criatura;
class Jogador;
class Partida;

// ------------------- EFEITO --- //
// Um efeito de carta guardado como valor (DP08): o tipo diz o que fazer,
// o gatilho diz quando e o TipoAlvo diz em quem. Assim as cartas podem ser
// descritas em arquivo de texto, sem uma classe por efeito.

class Efeito
{
public:
    // ------------------- CONSTRUTORES (SOBRECARGA) --- //

    /* Efeito numerico (dano, cura, compra, Dracmas, renda); duracao 0 = imediato */
    Efeito(TipoEfeito tipo, int valor, Gatilho gatilho, TipoAlvo alvo, int duracao = 0);

    /* Buff: o bonus de ataque/vida ja vem pronto em Atributos */
    Efeito(const Atributos& bonus, Gatilho gatilho, TipoAlvo alvo);

    // ------------------- APLICACAO --- //

    /* Executa o efeito. origem so e usada por efeitos de renda "enquanto na mesa" */
    void aplicar(Partida& partida, Jogador& dono, const Alvo& alvoEscolhido,
                 const Criatura* origem = nullptr) const;

    /* true quando o jogador precisa escolher o alvo (RN21) */
    bool precisaDeAlvo() const;

    /* Confere se o alvo escolhido respeita a restricao do efeito e esta em jogo */
    bool alvoEhValido(const Partida& partida, const Jogador& dono, const Alvo& alvoEscolhido) const;

    /* true se existe ao menos um alvo valido em jogo para este efeito */
    bool existeAlvoValido(const Partida& partida, const Jogador& dono) const;

    // ------------------- CONSULTA --- //

    TipoEfeito getTipo() const;
    int getValor() const;
    const Atributos& getBonus() const;
    Gatilho getGatilho() const;
    TipoAlvo getTipoAlvo() const;
    int getDuracao() const;

    /* Texto do efeito como aparece na carta (ex.: "Ao morrer: compra 1 carta") */
    std::string texto() const;

private:
    TipoEfeito tipo;
    int valor;
    Atributos bonus;
    Gatilho gatilho;
    TipoAlvo alvo;
    int duracao;

    /* Parte do texto que descreve o alvo (ex.: "a um alvo", "ao heroi inimigo") */
    std::string textoDoAlvo() const;

    /* Parte do texto que descreve o gatilho (ex.: "Ao entrar em campo: ") */
    std::string textoDoGatilho() const;

    /* Vida atual do alvo (heroi ou criatura), para o log mostrar quanto a cura recuperou de fato */
    int vidaDoAlvo(const Alvo& alvoEscolhido) const;
};

// ------------------- OPERADOR DE SAIDA --- //

/* Escreve o texto do efeito (usado nas cartas e no log) */
std::ostream& operator<<(std::ostream& saida, const Efeito& efeito);

#endif // EFEITO_H
