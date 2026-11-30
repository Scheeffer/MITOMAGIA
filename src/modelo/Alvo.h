#ifndef ALVO_H
#define ALVO_H

#include <string>

class Criatura;
class Heroi;

// ------------------- ALVO --- //
// Referencia leve ao alvo escolhido: uma criatura, um heroi ou nenhum.
// Nao e dono de nada; so aponta para objetos que vivem no Jogador (DP07).
// Chega como parametro e nunca e guardado.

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

    /* Nome para o log: nome da criatura ou personagem do heroi */
    std::string descricao() const;

    Criatura* getCriatura() const;
    Heroi* getHeroi() const;

private:
    Criatura* criatura;
    Heroi* heroi;
};

#endif // ALVO_H
