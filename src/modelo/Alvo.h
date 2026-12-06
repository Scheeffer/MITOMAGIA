#ifndef ALVO_H
#define ALVO_H

#include <string>

class Criatura;
class Heroi;

// ------------------- ALVO --- //
// Referencia leve ao alvo escolhido: uma criatura, um heroi ou nenhum.
// Nao e dono de nada; so aponta para objetos que vivem no Jogador (DP07).
// Chega como parametro; o unico lugar que o guarda e o EventoBatalha, ate a
// tela consumir os eventos (a carta continua existindo no descarte, DP01).

class Alvo
{
public:
    // ------------------- CONSTRUTORES (SOBRECARGA) --- //

    /* Nenhum alvo */
    Alvo();

    /* Alvo e uma criatura */
    explicit Alvo(Criatura& criatura);

    /* Alvo e um heroi */
    explicit Alvo(Heroi& heroi);

    // ------------------- ACOES SOBRE O ALVO --- //

    /* Repassa o dano para a criatura ou para o heroi apontado; devolve o dano efetivo */
    int receberDano(int dano) const;

    /* Repassa a cura para a criatura ou para o heroi apontado */
    void curar(int quantidade) const;

    // ------------------- CONSULTA --- //

    bool ehCriatura() const;
    bool ehHeroi() const;
    bool ehValido() const;

    /* Vida atual do heroi ou da criatura apontada (0 sem alvo) */
    int vidaAtual() const;

    /* Escudo atual do heroi (criatura e "sem alvo" nao tem escudo: 0) */
    int escudoAtual() const;

    /* true se o alvo e uma criatura com a Protecao ainda ativa */
    bool estaProtegido() const;

    /* Nome para o log: nome da criatura ou personagem do heroi */
    std::string descricao() const;

    Criatura* getCriatura() const;
    Heroi* getHeroi() const;

private:
    Criatura* criatura;
    Heroi* heroi;
};

#endif // ALVO_H
