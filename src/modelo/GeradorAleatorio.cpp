#include "GeradorAleatorio.h"

// ------------------- CONSTANTES --- //

// Limite (exclusivo) da semente sorteada; qualquer valor positivo serviria.
const int SEMENTE_MAXIMA = 1000000;

// ------------------- CONSTRUTORES --- //

/* Sorteia a semente no gerador global do Qt e a guarda para consulta */
GeradorAleatorio::GeradorAleatorio()
    : semente(QRandomGenerator::global()->bounded(SEMENTE_MAXIMA)),
      motor(semente)
{
}

/* Usa a semente recebida: a mesma semente gera a mesma sequencia */
GeradorAleatorio::GeradorAleatorio(int semente)
    : semente(semente),
      motor(semente)
{
}

// ------------------- SORTEIO --- //

/* bounded() do Qt exclui o limite superior, por isso o maximo + 1 */
int GeradorAleatorio::inteiro(int minimo, int maximo)
{
    if (maximo <= minimo) {
        return minimo;
    }
    return motor.bounded(minimo, maximo + 1);
}

// ------------------- CONSULTA --- //

int GeradorAleatorio::getSemente() const
{
    return semente;
}
