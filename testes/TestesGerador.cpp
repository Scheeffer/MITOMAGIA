#include "Testes.h"

#include "modelo/GeradorAleatorio.h"

// ------------------- CONSTANTES --- //

const int SEMENTE_TESTE = 42;
const int QUANTIDADE_SORTEIOS = 1000;
const int MINIMO_SORTEIO = 1;
const int MAXIMO_SORTEIO = 6;

// ------------------- TESTES DO GERADOR ALEATORIO --- //

/* Sorteios ficam no intervalo, cobrem os extremos e se repetem com a mesma semente */
void testarGeradorAleatorio(Verificador& verificador)
{
    verificador.secao("GeradorAleatorio");

    GeradorAleatorio gerador(SEMENTE_TESTE);
    bool dentroDoIntervalo = true;
    bool saiuMinimo = false;
    bool saiuMaximo = false;
    for (int i = 0; i < QUANTIDADE_SORTEIOS; i++) {
        int valor = gerador.inteiro(MINIMO_SORTEIO, MAXIMO_SORTEIO);
        if (valor < MINIMO_SORTEIO || valor > MAXIMO_SORTEIO) {
            dentroDoIntervalo = false;
        }
        if (valor == MINIMO_SORTEIO) {
            saiuMinimo = true;
        }
        if (valor == MAXIMO_SORTEIO) {
            saiuMaximo = true;
        }
    }
    verificador.verificar(dentroDoIntervalo, "inteiro(1, 6) fica sempre entre 1 e 6");
    verificador.verificar(saiuMinimo && saiuMaximo, "inteiro(1, 6) sorteia os dois extremos");

    GeradorAleatorio primeiro(SEMENTE_TESTE);
    GeradorAleatorio segundo(SEMENTE_TESTE);
    bool mesmaSequencia = true;
    for (int i = 0; i < QUANTIDADE_SORTEIOS; i++) {
        if (primeiro.inteiro(MINIMO_SORTEIO, MAXIMO_SORTEIO)
            != segundo.inteiro(MINIMO_SORTEIO, MAXIMO_SORTEIO)) {
            mesmaSequencia = false;
        }
    }
    verificador.verificar(mesmaSequencia, "mesma semente gera a mesma sequencia");

    verificador.verificar(gerador.inteiro(3, 3) == 3, "inteiro(3, 3) devolve 3");
    verificador.verificar(gerador.getSemente() == SEMENTE_TESTE, "getSemente() devolve a semente fixa");
}
