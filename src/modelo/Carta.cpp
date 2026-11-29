#include "Carta.h"

// ------------------- CICLO DE VIDA --- //

Carta::Carta(const std::string& id, const std::string& nome, int custo, ClasseCarta classe,
             const std::string& caminhoArte)
    : id(id),
      nome(nome),
      caminhoArte(caminhoArte),
      frase(),
      custo(custo),
      classe(classe)
{
}

/* Nada a liberar: os efeitos sao valores e somem junto com o vector */
Carta::~Carta()
{
}

// ------------------- TEXTO --- //

/* Efeitos separados por "; " (a Criatura acrescenta as palavras-chave antes) */
std::string Carta::texto() const
{
    std::string resultado;
    for (int i = 0; i < static_cast<int>(efeitos.size()); i++) {
        if (i > 0) {
            resultado += "; ";
        }
        resultado += efeitos[i].texto();
    }
    return resultado;
}

/* Feitico nao tem ataque nem vida */
Atributos Carta::getAtributos() const
{
    return Atributos();
}

// ------------------- FRASE COMICA --- //

void Carta::setFrase(const std::string& novaFrase)
{
    frase = novaFrase;
}

const std::string& Carta::getFrase() const
{
    return frase;
}

// ------------------- EFEITOS --- //

void Carta::adicionarEfeito(const Efeito& efeito)
{
    efeitos.push_back(efeito);
}

const std::vector<Efeito>& Carta::getEfeitos() const
{
    return efeitos;
}

bool Carta::precisaDeAlvo(Gatilho gatilho) const
{
    for (int i = 0; i < static_cast<int>(efeitos.size()); i++) {
        if (efeitos[i].getGatilho() == gatilho && efeitos[i].precisaDeAlvo()) {
            return true;
        }
    }
    return false;
}

// ------------------- OPERADORES --- //

bool Carta::operator==(const Carta& outra) const
{
    return id == outra.id;
}

// ------------------- CONSULTA --- //

const std::string& Carta::getId() const
{
    return id;
}

const std::string& Carta::getNome() const
{
    return nome;
}

const std::string& Carta::getCaminhoArte() const
{
    return caminhoArte;
}

int Carta::getCusto() const
{
    return custo;
}

ClasseCarta Carta::getClasse() const
{
    return classe;
}

// ------------------- OPERADOR DE SAIDA --- //

/* Usa so a interface publica: nao precisa de friend */
std::ostream& operator<<(std::ostream& saida, const Carta& carta)
{
    saida << carta.getNome() << " (" << carta.getCusto() << ")";
    std::string corpo = carta.texto();
    if (!corpo.empty()) {
        saida << ": " << corpo;
    }
    return saida;
}
