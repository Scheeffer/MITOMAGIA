#ifndef REGISTROPARTIDA_H
#define REGISTROPARTIDA_H

#include "modelo/Enumeracoes.h"

#include <ostream>
#include <string>

// ------------------- REGISTRO DE PARTIDA --- //
// Uma partida terminada: uma linha de historico.txt.
// Formato: data;heroiJogador;classeJogador;heroiIA;resultado;turnos

class RegistroPartida
{
public:
    // ------------------- CONSTRUTORES (SOBRECARGA) --- //

    /* Registro montado ao fim da partida */
    RegistroPartida(const std::string& data, const std::string& heroiJogador, ClasseHeroi classeJogador,
                    const std::string& heroiIA, ResultadoPartida resultado, int turnos);

    /* Registro lido de uma linha do arquivo; ehValido() diz se a linha estava correta */
    explicit RegistroPartida(const std::string& linha);

    // ------------------- CONSULTA --- //

    /* false quando a linha lida estava mal formada (sem excecoes: o construtor so marca) */
    bool ehValido() const;

    const std::string& getData() const;
    const std::string& getHeroiJogador() const;
    ClasseHeroi getClasseJogador() const;
    const std::string& getHeroiIA() const;
    ResultadoPartida getResultado() const;
    int getTurnos() const;

private:
    std::string data;
    std::string heroiJogador;
    ClasseHeroi classeJogador;
    std::string heroiIA;
    ResultadoPartida resultado;
    int turnos;
    bool valido;
};

// ------------------- OPERADOR DE SAIDA --- //

/* Escreve o registro no formato da linha do arquivo (sem quebra de linha) */
std::ostream& operator<<(std::ostream& saida, const RegistroPartida& registro);

#endif // REGISTROPARTIDA_H
