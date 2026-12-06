#include "EventoBatalha.h"

// ------------------- CONSTANTES --- //

/* Sinal de menos tipografico (U+2212): mais largo que o hifen, como nos jogos de cartas */
const char* const SINAL_MENOS = "−";
const char* const SINAL_MAIS = "+";
const char* const TEXTO_PROTECAO_PERDIDA = "Proteção";

// ------------------- AUXILIARES DO ARQUIVO --- //

/* Numero sempre com sinal: "+2", "+0", "−1" */
std::string comSinal(int numero)
{
    if (numero < 0) {
        return std::string(SINAL_MENOS) + std::to_string(-numero);
    }
    return std::string(SINAL_MAIS) + std::to_string(numero);
}

// ------------------- CONSTRUTORES (SOBRECARGA) --- //

EventoBatalha::EventoBatalha(const Alvo& alvo, TipoEventoBatalha tipo, int quantidade)
    : alvo(alvo),
      tipo(tipo),
      quantidade(quantidade),
      bonus()
{
}

EventoBatalha::EventoBatalha(const Alvo& alvo, const Atributos& bonus)
    : alvo(alvo),
      tipo(TipoEventoBatalha::Bonus),
      quantidade(0),
      bonus(bonus)
{
}

// ------------------- CONSULTA --- //

const Alvo& EventoBatalha::getAlvo() const
{
    return alvo;
}

TipoEventoBatalha EventoBatalha::getTipo() const
{
    return tipo;
}

int EventoBatalha::getQuantidade() const
{
    return quantidade;
}

const Atributos& EventoBatalha::getBonus() const
{
    return bonus;
}

std::string EventoBatalha::texto() const
{
    switch (tipo) {
    case TipoEventoBatalha::DanoVida:
    case TipoEventoBatalha::DanoEscudo:
        return std::string(SINAL_MENOS) + std::to_string(quantidade);
    case TipoEventoBatalha::Cura:
        return std::string(SINAL_MAIS) + std::to_string(quantidade);
    case TipoEventoBatalha::Bonus:
        return comSinal(bonus.getAtaque()) + "/" + comSinal(bonus.getVida());
    case TipoEventoBatalha::ProtecaoPerdida:
        return std::string(SINAL_MENOS) + TEXTO_PROTECAO_PERDIDA;
    }
    return "";
}
