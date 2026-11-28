#include "LogPartida.h"

// ------------------- REGISTRO --- //

void LogPartida::registrar(const std::string& linha)
{
    linhas.push_back(linha);
}

// ------------------- CONSULTA --- //

std::vector<std::string> LogPartida::ultimas(int n) const
{
    std::vector<std::string> resultado;
    int inicio = quantidade() - n;
    if (inicio < 0) {
        inicio = 0;
    }
    for (int i = inicio; i < quantidade(); i++) {
        resultado.push_back(linhas[i]);
    }
    return resultado;
}

int LogPartida::quantidade() const
{
    return static_cast<int>(linhas.size());
}
