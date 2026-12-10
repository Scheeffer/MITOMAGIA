// ------------------- MITOMAGIA - TESTES DO MODELO --- //
// Executavel de console, sem framework externo. Retorna 0 se tudo passar
// e 1 se houver qualquer falha (assim o CTest e o Qt Creator detectam o erro).

#include "Testes.h"

#include <iostream>

// ------------------- MAIN --- //

int main()
{
    std::cout << "MITOMAGIA - testes do modelo" << std::endl;

    Verificador verificador;
    testarGeradorAleatorio(verificador);
    testarTesouro(verificador);
    testarHeroi(verificador);
    testarCartas(verificador);
    testarZonas(verificador);
    testarPartida(verificador);
    testarEventos(verificador);
    testarCartasNovas(verificador);
    testarPersistencia(verificador);

    verificador.imprimirResumo();
    if (verificador.getFalhas() > 0) {
        return 1;
    }
    return 0;
}
