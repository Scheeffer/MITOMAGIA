#ifndef CARTA_H
#define CARTA_H

#include "Efeito.h"
#include "Enumeracoes.h"

#include <ostream>
#include <string>
#include <vector>

class Alvo;
class Jogador;
class Partida;

// ------------------- CARTA (ABSTRATA) --- //
// Dados e comportamento comuns de toda carta. jogar(), tipo(), clonar() e
// podeSerJogada() sao virtuais puros: a Partida chama jogar() sem saber se a
// carta e Criatura ou Feitico (polimorfismo).

class Carta
{
public:
    // ------------------- CICLO DE VIDA --- //

    Carta(const std::string& id, const std::string& nome, int custo, ClasseCarta classe,
          const std::string& caminhoArte);

    /* Virtual: delete por ponteiro de Carta chama o destrutor da filha */
    virtual ~Carta();

    // ------------------- COMPORTAMENTO POLIMORFICO --- //

    /* Efeito de jogar a carta (a Partida ja cobrou o custo e a tirou da mao) */
    virtual void jogar(Partida& partida, Jogador& dono, const Alvo& alvo) = 0;

    /* Regras proprias do tipo de carta para poder jogar (mesa cheia, alvo obrigatorio...) */
    virtual bool podeSerJogada(const Partida& partida, const Jogador& dono, const Alvo& alvo) const = 0;

    virtual TipoCarta tipo() const = 0;

    /* Tipo como aparece na carta (ex.: "Criatura — Monstro", "Feitiço") */
    virtual std::string descricaoTipo() const = 0;

    /* Copia polimorfica: o Catalogo entrega copias dos modelos para o deck */
    virtual Carta* clonar() const = 0;

    /* Texto do corpo da carta: palavras-chave e efeitos */
    virtual std::string texto() const;

    /* Ataque e vida atuais (0/0 fora da Criatura): a interface os mostra sem cast */
    virtual Atributos getAtributos() const;

    // ------------------- FRASE COMICA --- //

    /* Frase de humor da carta (ex.: "ainda esta lendo o manual do escudo"); opcional */
    void setFrase(const std::string& novaFrase);
    const std::string& getFrase() const;

    // ------------------- EFEITOS --- //

    void adicionarEfeito(const Efeito& efeito);
    const std::vector<Efeito>& getEfeitos() const;

    /* true se algum efeito com o gatilho dado exige escolher alvo */
    bool precisaDeAlvo(Gatilho gatilho) const;

    // ------------------- OPERADORES --- //

    /* Duas cartas sao "a mesma carta" quando tem o mesmo id (copias do mesmo modelo) */
    bool operator==(const Carta& outra) const;

    // ------------------- CONSULTA --- //

    const std::string& getId() const;
    const std::string& getNome() const;
    const std::string& getCaminhoArte() const;
    int getCusto() const;
    ClasseCarta getClasse() const;

private:
    std::string id;
    std::string nome;
    std::string caminhoArte;
    std::string frase;
    int custo;
    ClasseCarta classe;
    std::vector<Efeito> efeitos;
};

// ------------------- OPERADOR DE SAIDA --- //

/* Escreve "Nome (custo): texto" */
std::ostream& operator<<(std::ostream& saida, const Carta& carta);

#endif // CARTA_H
