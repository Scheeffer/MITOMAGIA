#ifndef VERIFICADOR_H
#define VERIFICADOR_H

#include <string>

// ------------------- VERIFICADOR --- //
// Mini "framework" de testes: cada verificacao imprime OK ou FALHA e e contada.
// No fim, o main imprime o total e retorna diferente de zero se houver falha.

class Verificador
{
public:
    Verificador();

    // ------------------- VERIFICACOES --- //

    /* Registra uma verificacao: imprime OK ou FALHA seguido da descricao */
    void verificar(bool condicao, const std::string& descricao);

    /* Imprime um titulo para agrupar as verificacoes de uma area */
    void secao(const std::string& titulo);

    // ------------------- RESULTADO --- //

    /* Imprime o total de verificacoes e de falhas */
    void imprimirResumo() const;

    int getTotal() const;
    int getFalhas() const;

private:
    int total;
    int falhas;
};

#endif // VERIFICADOR_H
