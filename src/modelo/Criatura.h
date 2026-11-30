#ifndef CRIATURA_H
#define CRIATURA_H

#include "Atributos.h"
#include "Carta.h"

class Heroi;

// ------------------- CRIATURA --- //
// Carta que fica na mesa e combate. Monstro e Lacaio sao so uma categoria (DP02).
// Palavras-chave: Provocar, Investida e Protecao (ignora o primeiro dano).

class Criatura : public Carta
{
public:
    // ------------------- CONSTRUTOR --- //

    Criatura(const std::string& id, const std::string& nome, int custo, ClasseCarta classe,
             const std::string& caminhoArte, CategoriaCriatura categoria, const Atributos& base,
             bool provocar, bool investida, bool protecao);

    // ------------------- COMPORTAMENTO POLIMORFICO --- //

    /* Vai para a mesa, dispara "Ao entrar em campo" e registra "Enquanto na mesa" */
    void jogar(Partida& partida, Jogador& dono, const Alvo& alvo) override;

    /* Exige espaco na mesa e, se o efeito de entrada tiver alvo disponivel, um alvo valido */
    bool podeSerJogada(const Partida& partida, const Jogador& dono, const Alvo& alvo) const override;

    TipoCarta tipo() const override;

    /* "Criatura — Monstro" ou "Criatura — Lacaio" (DP02: a categoria e so um atributo) */
    std::string descricaoTipo() const override;

    Carta* clonar() const override;

    /* Palavras-chave seguidas dos efeitos */
    std::string texto() const override;

    /* Ataque e vida atuais (com dano e buffs) */
    Atributos getAtributos() const override;

    // ------------------- COMBATE (SOBRECARGA DE atacar) --- //

    /* Dano mutuo (RN23): devolve o dano efetivo causado; danoSofrido recebe o do contra-ataque */
    int atacar(Criatura& defensor, int& danoSofrido);

    /* Ataque ao heroi: so o heroi recebe dano; devolve o dano efetivo causado */
    int atacar(Heroi& heroi);

    /* Protecao absorve o primeiro dano; a vida nao fica negativa; devolve a vida perdida de fato */
    int receberDano(int dano);

    /* Restaura vida sem passar da vida maxima */
    void curar(int quantidade);

    /* Buff permanente: soma o bonus ao ataque e a vida (DP10) */
    void aplicarBuff(const Atributos& bonus);

    /* Pode atacar se esta viva, tem ataque, nao atacou e nao entrou neste turno (salvo Investida) */
    bool podeAtacar() const;

    bool estaViva() const;

    // ------------------- TURNO E CICLO --- //

    /* Inicio do turno do dono: libera o ataque */
    void novoTurno();

    /* Volta ao estado impresso (atributos base e Protecao) ao ir para o descarte */
    void reiniciar();

    // ------------------- CONSULTA --- //

    CategoriaCriatura getCategoria() const;
    const Atributos& getBase() const;
    int getAtaque() const;
    int getVida() const;
    int getVidaMaxima() const;
    bool temProvocar() const;
    bool temInvestida() const;
    bool temProtecao() const;
    bool estaProtegida() const;
    bool getJaAtacou() const;
    bool getEntrouNesteTurno() const;

private:
    CategoriaCriatura categoria;
    Atributos base;
    int ataque;
    int vida;
    int vidaMaxima;
    bool provocar;
    bool investida;
    bool protecao;
    bool protecaoAtiva;
    bool jaAtacou;
    bool entrouNesteTurno;
};

#endif // CRIATURA_H
