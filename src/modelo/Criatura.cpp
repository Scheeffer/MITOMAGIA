#include "Criatura.h"

#include "Alvo.h"
#include "Heroi.h"
#include "Jogador.h"
#include "Mesa.h"
#include "Partida.h"

// ------------------- CONSTRUTOR --- //

/* Ataque e vida comecam iguais aos atributos base impressos na carta */
Criatura::Criatura(const std::string& id, const std::string& nome, int custo, ClasseCarta classe,
                   const std::string& caminhoArte, CategoriaCriatura categoria,
                   const Atributos& base, bool provocar, bool investida, bool protecao)
    : Carta(id, nome, custo, classe, caminhoArte),
      categoria(categoria),
      base(base),
      ataque(base.getAtaque()),
      vida(base.getVida()),
      vidaMaxima(base.getVida()),
      provocar(provocar),
      investida(investida),
      protecao(protecao),
      protecaoAtiva(protecao),
      jaAtacou(false),
      entrouNesteTurno(false)
{
}

// ------------------- COMPORTAMENTO POLIMORFICO --- //

/* A validade do alvo e decidida antes de entrar na mesa: a criatura nao e alvo de si mesma */
void Criatura::jogar(Partida& partida, Jogador& dono, const Alvo& alvo)
{
    bool alvoValido = alvo.getCriatura() != this;

    dono.getMesa().adicionar(this);
    entrouNesteTurno = true;
    jaAtacou = false;

    const std::vector<Efeito>& efeitos = getEfeitos();
    for (int i = 0; i < static_cast<int>(efeitos.size()); i++) {
        const Efeito& efeito = efeitos[i];
        switch (efeito.getGatilho()) {
        case Gatilho::AoEntrarEmCampo:
            if (!efeito.precisaDeAlvo()
                || (alvoValido && efeito.alvoEhValido(partida, dono, alvo))) {
                efeito.aplicar(partida, dono, alvo);
            }
            break;
        case Gatilho::EnquantoNaMesa:
            efeito.aplicar(partida, dono, alvo, this);
            break;
        case Gatilho::AoJogar:
        case Gatilho::AoMorrer:
            break;
        }
    }
}

/* Como no Hearthstone: com alvo disponivel o efeito de entrada exige um; sem alvo, entra sem efeito */
bool Criatura::podeSerJogada(const Partida& partida, const Jogador& dono, const Alvo& alvo) const
{
    if (dono.getMesa().estaCheia()) {
        return false;
    }
    const std::vector<Efeito>& efeitos = getEfeitos();
    for (int i = 0; i < static_cast<int>(efeitos.size()); i++) {
        const Efeito& efeito = efeitos[i];
        if (efeito.getGatilho() == Gatilho::AoEntrarEmCampo && efeito.precisaDeAlvo()
            && efeito.existeAlvoValido(partida, dono)
            && !efeito.alvoEhValido(partida, dono, alvo)) {
            return false;
        }
    }
    return true;
}

TipoCarta Criatura::tipo() const
{
    return TipoCarta::Criatura;
}

std::string Criatura::descricaoTipo() const
{
    return "Criatura — " + paraTexto(categoria);
}

/* O construtor de copia padrao basta: nenhum atributo e ponteiro dono de memoria */
Carta* Criatura::clonar() const
{
    return new Criatura(*this);
}

std::string Criatura::texto() const
{
    std::string palavrasChave;
    if (provocar) {
        palavrasChave += "Provocar";
    }
    if (investida) {
        palavrasChave += palavrasChave.empty() ? "Investida" : "; Investida";
    }
    if (protecao) {
        palavrasChave += palavrasChave.empty() ? "Proteção" : "; Proteção";
    }

    std::string efeitos = Carta::texto();
    if (palavrasChave.empty()) {
        return efeitos;
    }
    if (efeitos.empty()) {
        return palavrasChave;
    }
    return palavrasChave + "; " + efeitos;
}

Atributos Criatura::getAtributos() const
{
    return Atributos(ataque, vida);
}

// ------------------- COMBATE (SOBRECARGA DE atacar) --- //

/* Os dois ataques sao lidos antes de aplicar, para o resultado nao depender da ordem */
int Criatura::atacar(Criatura& defensor, int& danoSofrido)
{
    int ataqueDoDefensor = defensor.getAtaque();
    int danoCausado = defensor.receberDano(ataque);
    danoSofrido = receberDano(ataqueDoDefensor);
    jaAtacou = true;
    return danoCausado;
}

int Criatura::atacar(Heroi& heroi)
{
    jaAtacou = true;
    return heroi.receberDano(ataque);
}

int Criatura::receberDano(int dano)
{
    if (dano <= 0) {
        return 0;
    }
    if (protecaoAtiva) {
        protecaoAtiva = false;
        return 0;
    }
    int vidaAntes = vida;
    vida -= dano;
    if (vida < 0) {
        vida = 0;
    }
    return vidaAntes - vida;
}

void Criatura::curar(int quantidade)
{
    if (quantidade <= 0 || !estaViva()) {
        return;
    }
    vida += quantidade;
    if (vida > vidaMaxima) {
        vida = vidaMaxima;
    }
}

/* Usa o operator+ de Atributos; o buff de vida tambem aumenta a vida maxima */
void Criatura::aplicarBuff(const Atributos& bonus)
{
    Atributos atual(ataque, vida);
    Atributos resultado = atual + bonus;
    ataque = resultado.getAtaque();
    vida = resultado.getVida();
    vidaMaxima += bonus.getVida();
}

bool Criatura::podeAtacar() const
{
    if (!estaViva() || ataque <= 0 || jaAtacou) {
        return false;
    }
    return !entrouNesteTurno || investida;
}

bool Criatura::estaViva() const
{
    return vida > 0;
}

// ------------------- TURNO E CICLO --- //

void Criatura::novoTurno()
{
    jaAtacou = false;
    entrouNesteTurno = false;
}

/* Necessario porque o descarte volta a ser deck (RN31): a carta reaparece como nova */
void Criatura::reiniciar()
{
    ataque = base.getAtaque();
    vida = base.getVida();
    vidaMaxima = base.getVida();
    protecaoAtiva = protecao;
    jaAtacou = false;
    entrouNesteTurno = false;
}

// ------------------- CONSULTA --- //

CategoriaCriatura Criatura::getCategoria() const
{
    return categoria;
}

const Atributos& Criatura::getBase() const
{
    return base;
}

int Criatura::getAtaque() const
{
    return ataque;
}

int Criatura::getVida() const
{
    return vida;
}

int Criatura::getVidaMaxima() const
{
    return vidaMaxima;
}

bool Criatura::temProvocar() const
{
    return provocar;
}

bool Criatura::temInvestida() const
{
    return investida;
}

bool Criatura::temProtecao() const
{
    return protecao;
}

bool Criatura::estaProtegida() const
{
    return protecaoAtiva;
}

bool Criatura::getJaAtacou() const
{
    return jaAtacou;
}

bool Criatura::getEntrouNesteTurno() const
{
    return entrouNesteTurno;
}
