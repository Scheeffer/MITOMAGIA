#ifndef ATRIBUTOS_H
#define ATRIBUTOS_H

// ------------------- ATRIBUTOS --- //
// Par ataque/vida de uma criatura. Tambem representa o bonus de um Buff:
// aplicar um buff e somar dois Atributos (sobrecarga do operador +).

class Atributos
{
public:
    // ------------------- CONSTRUTOR --- //

    /* Parametros padrao: Atributos() vale 0/0 */
    explicit Atributos(int ataque = 0, int vida = 0);

    // ------------------- OPERADORES --- //

    /* Soma ataque com ataque e vida com vida (usado no Buff) */
    Atributos operator+(const Atributos& outro) const;

    /* Dois Atributos sao iguais quando ataque e vida coincidem */
    bool operator==(const Atributos& outro) const;

    // ------------------- CONSULTA --- //

    int getAtaque() const;
    int getVida() const;

private:
    int ataque;
    int vida;
};

#endif // ATRIBUTOS_H
