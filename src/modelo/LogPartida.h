#ifndef LOGPARTIDA_H
#define LOGPARTIDA_H

#include <string>
#include <vector>

// ------------------- LOG DA PARTIDA --- //
// Eventos da partida, exibidos no canto esquerdo da tela (RF13).

class LogPartida
{
public:
    /* Acrescenta uma linha ao fim do log */
    void registrar(const std::string& linha);

    /* As n linhas mais recentes, da mais antiga para a mais nova */
    std::vector<std::string> ultimas(int n) const;

    int quantidade() const;

private:
    std::vector<std::string> linhas;
};

#endif // LOGPARTIDA_H
