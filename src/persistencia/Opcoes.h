#ifndef OPCOES_H
#define OPCOES_H

#include <string>

// ------------------- OPCOES --- //
// Preferencias do jogador (RF17), gravadas em opcoes.txt: a pausa entre as
// acoes da IA e o relogio do turno. Formato: "chave;valor" por linha.

class Opcoes
{
public:
    /* Comeca com os valores padrao */
    Opcoes();

    // ------------------- ARQUIVO --- //

    /* Le as preferencias (linha invalida e ignorada); false se nao abrir, e os valores ficam */
    bool carregar(const std::string& caminho);

    /* Grava as preferencias; false se o arquivo nao abrir */
    bool salvar(const std::string& caminho) const;

    // ------------------- PAUSA DA IA --- //

    /* Pausa entre as acoes da IA, em milissegundos */
    int getPausaIA() const;

    /* Ajusta a pausa, sempre dentro da faixa permitida */
    void setPausaIA(int milissegundos);

    /* Faixa permitida da pausa, para a interface nao oferecer valor que seria corrigido */
    int getPausaIAMinima() const;
    int getPausaIAMaxima() const;

    // ------------------- RELOGIO DO TURNO --- //

    /* Relogio de 60 s por turno (RN07); desligado, nenhum turno tem limite de tempo */
    bool getRelogioLigado() const;
    void setRelogioLigado(bool ligado);

private:
    const int PAUSA_IA_PADRAO = 1000;
    const int PAUSA_IA_MINIMA = 200;
    const int PAUSA_IA_MAXIMA = 5000;
    const bool RELOGIO_LIGADO_PADRAO = true;

    int pausaIA;
    bool relogioLigado;
};

#endif // OPCOES_H
