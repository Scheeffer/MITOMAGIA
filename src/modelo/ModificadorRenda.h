#ifndef MODIFICADORRENDA_H
#define MODIFICADORRENDA_H

class Criatura;

// ------------------- MODIFICADOR DE RENDA --- //
// Um efeito de renda ativo no Tesouro (DP09). Ha dois tipos de duracao:
//  - por N turnos: conta os proximos N inicios de turno do jogador afetado;
//  - enquanto na mesa: dura enquanto a criatura de origem estiver em campo.

class ModificadorRenda
{
public:
    // ------------------- CONSTRUTORES (SOBRECARGA) --- //

    /* Modificador por N turnos (ex.: Velo de Ouro, +1 por 3 turnos) */
    ModificadorRenda(int valor, int turnos);

    /* Modificador enquanto a criatura de origem estiver na mesa (ex.: Sacerdote Dizimista) */
    ModificadorRenda(int valor, const Criatura* origem);

    // ------------------- REGRAS --- //

    /* Desconta um turno; devolve true quando o modificador expirou */
    bool passarTurno();

    /* true quando a duracao depende da criatura de origem */
    bool ehEnquantoNaMesa() const;

    // ------------------- CONSULTA --- //

    int getValor() const;
    int getTurnosRestantes() const;
    const Criatura* getOrigem() const;

private:
    int valor;
    int turnosRestantes;
    const Criatura* origem;
};

#endif // MODIFICADORRENDA_H
