#include "Verificador.h"

#include <iostream>

// ------------------- CONSTRUTOR --- //

Verificador::Verificador()
    : total(0),
      falhas(0)
{
}

// ------------------- VERIFICACOES --- //

/* Conta a verificacao e, se a condicao for falsa, conta tambem a falha */
void Verificador::verificar(bool condicao, const std::string& descricao)
{
    total++;
    if (condicao) {
        std::cout << "  OK     " << descricao << std::endl;
    } else {
        falhas++;
        std::cout << "  FALHA  " << descricao << std::endl;
    }
}

/* Linha em branco e titulo, para separar as areas na saida */
void Verificador::secao(const std::string& titulo)
{
    std::cout << std::endl << "[" << titulo << "]" << std::endl;
}

// ------------------- RESULTADO --- //

void Verificador::imprimirResumo() const
{
    std::cout << std::endl
              << "Total: " << total << " verificacoes, "
              << falhas << " falha(s)" << std::endl;
}

int Verificador::getTotal() const
{
    return total;
}

int Verificador::getFalhas() const
{
    return falhas;
}
