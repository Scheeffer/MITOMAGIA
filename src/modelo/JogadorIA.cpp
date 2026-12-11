#include "JogadorIA.h"

#include "Carta.h"
#include "Criatura.h"
#include "Partida.h"

// ------------------- CONSTRUTOR --- //

JogadorIA::JogadorIA(const std::string& nome, const Heroi& heroi)
    : Jogador(nome, heroi)
{
}

// ------------------- DECISOES --- //

/* Cada ramo que retorna true gastou algo (carta, poder ou ataque): o turno sempre termina */
bool JogadorIA::executarProximaAcao(Partida& partida)
{
    if (partida.terminou() || &partida.jogadorDaVez() != this) {
        return false;
    }

    Alvo alvoDaCarta;
    int indiceCarta = escolherCarta(partida, alvoDaCarta);
    if (indiceCarta != NENHUMA && partida.jogarCarta(indiceCarta, alvoDaCarta)) {
        return true;
    }

    if (getHeroi().podeUsarPoder(getTesouro().getEstoque())) {
        Alvo alvoDoPoder = alvoParaDano(partida.adversarioDe(*this), getHeroi().getDanoPoder(), true);
        if (partida.usarPoder(alvoDoPoder)) {
            return true;
        }
    }

    int atacante = NENHUMA;
    int defensor = NENHUMA;
    if (escolherAtaque(partida, atacante, defensor)) {
        if (defensor == ATAQUE_AO_HEROI) {
            return partida.atacar(atacante);
        }
        return partida.atacar(atacante, defensor);
    }
    return false;
}

/* Da ultima para a primeira; substituir() mantem a posicao, entao os indices nao mudam */
void JogadorIA::fazerMulligan(Partida& partida)
{
    for (int i = getMao().quantidade() - 1; i >= 0; i--) {
        if (getMao().cartaEm(i)->getCusto() >= CUSTO_MINIMO_TROCA) {
            partida.trocarCartasMulligan(*this, i);
        }
    }
}

bool JogadorIA::controladoPorIA() const
{
    return true;
}

// ------------------- ESCOLHAS --- //

int JogadorIA::escolherCarta(Partida& partida, Alvo& alvoEscolhido)
{
    int melhor = NENHUMA;
    int melhorCusto = NENHUMA;
    for (int i = 0; i < getMao().quantidade(); i++) {
        Carta* carta = getMao().cartaEm(i);
        if (carta->getCusto() > getTesouro().getEstoque() || carta->getCusto() <= melhorCusto) {
            continue;
        }
        Alvo alvo = escolherAlvo(partida, *carta);
        if (carta->podeSerJogada(partida, *this, alvo)) {
            melhor = i;
            melhorCusto = carta->getCusto();
            alvoEscolhido = alvo;
        }
    }
    return melhor;
}

/* Cada carta do catalogo tem no maximo um efeito com alvo escolhido */
Alvo JogadorIA::escolherAlvo(Partida& partida, const Carta& carta)
{
    const std::vector<Efeito>& efeitos = carta.getEfeitos();
    for (int i = 0; i < static_cast<int>(efeitos.size()); i++) {
        const Efeito& efeito = efeitos[i];
        if (!efeito.precisaDeAlvo()) {
            continue;
        }
        switch (efeito.getTipo()) {
        case TipoEfeito::Dano:
            return alvoParaDano(partida.adversarioDe(*this), efeito.getValor(),
                                efeito.getTipoAlvo() == TipoAlvo::Escolhido);
        case TipoEfeito::Cura:
            return alvoParaCura();
        case TipoEfeito::Buff:
            return alvoParaBuff();
        case TipoEfeito::ComprarCarta:
        case TipoEfeito::GanharDracmas:
        case TipoEfeito::AumentarRenda:
        case TipoEfeito::RoubarDracmas:
        case TipoEfeito::ReduzirRenda:
            return Alvo();
        }
    }
    return Alvo();
}

bool JogadorIA::escolherAtaque(Partida& partida, int& atacante, int& defensor)
{
    const Mesa& mesaInimiga = partida.adversarioDe(*this).getMesa();
    for (int i = 0; i < getMesa().quantidade(); i++) {
        const Criatura* criatura = getMesa().criaturaEm(i);
        if (!criatura->podeAtacar()) {
            continue;
        }
        atacante = i;
        if (mesaInimiga.temProvocar()) {
            defensor = provocarMaisFraco(mesaInimiga);
            return true;
        }
        int troca = trocaVantajosa(*criatura, mesaInimiga);
        defensor = (troca != NENHUMA) ? troca : ATAQUE_AO_HEROI;
        return true;
    }
    return false;
}

// ------------------- AUXILIARES --- //

Alvo JogadorIA::alvoParaDano(Jogador& inimigo, int dano, bool podeSerHeroi)
{
    Mesa& mesa = inimigo.getMesa();
    Criatura* melhor = nullptr;
    for (int i = 0; i < mesa.quantidade(); i++) {
        Criatura* criatura = mesa.criaturaEm(i);
        if (morreCom(*criatura, dano)
            && (melhor == nullptr || criatura->getAtaque() > melhor->getAtaque())) {
            melhor = criatura;
        }
    }
    if (melhor != nullptr) {
        return Alvo(*melhor);
    }
    if (podeSerHeroi) {
        return Alvo(inimigo.getHeroi());
    }

    // Efeito so em criatura e nenhuma morre: acerta a de maior ataque.
    for (int i = 0; i < mesa.quantidade(); i++) {
        Criatura* criatura = mesa.criaturaEm(i);
        if (melhor == nullptr || criatura->getAtaque() > melhor->getAtaque()) {
            melhor = criatura;
        }
    }
    if (melhor != nullptr) {
        return Alvo(*melhor);
    }
    return Alvo();
}

Alvo JogadorIA::alvoParaCura()
{
    if (getHeroi().getVida() < getHeroi().getVidaMaxima()) {
        return Alvo(getHeroi());
    }
    Criatura* maisFerida = nullptr;
    int maiorFerimento = 0;
    for (int i = 0; i < getMesa().quantidade(); i++) {
        Criatura* criatura = getMesa().criaturaEm(i);
        int ferimento = criatura->getVidaMaxima() - criatura->getVida();
        if (ferimento > maiorFerimento) {
            maiorFerimento = ferimento;
            maisFerida = criatura;
        }
    }
    if (maisFerida != nullptr) {
        return Alvo(*maisFerida);
    }
    return Alvo();
}

Alvo JogadorIA::alvoParaBuff()
{
    Criatura* melhor = nullptr;
    for (int i = 0; i < getMesa().quantidade(); i++) {
        Criatura* criatura = getMesa().criaturaEm(i);
        if (melhor == nullptr || criatura->getAtaque() > melhor->getAtaque()) {
            melhor = criatura;
        }
    }
    if (melhor != nullptr) {
        return Alvo(*melhor);
    }
    return Alvo();
}

int JogadorIA::provocarMaisFraco(const Mesa& mesaInimiga) const
{
    int escolhido = NENHUMA;
    for (int i = 0; i < mesaInimiga.quantidade(); i++) {
        const Criatura* criatura = mesaInimiga.criaturaEm(i);
        if (!criatura->temProvocar()) {
            continue;
        }
        if (escolhido == NENHUMA || criatura->getVida() < mesaInimiga.criaturaEm(escolhido)->getVida()) {
            escolhido = i;
        }
    }
    return escolhido;
}

int JogadorIA::trocaVantajosa(const Criatura& atacante, const Mesa& mesaInimiga) const
{
    int escolhido = NENHUMA;
    for (int i = 0; i < mesaInimiga.quantidade(); i++) {
        const Criatura* defensor = mesaInimiga.criaturaEm(i);
        bool mata = morreCom(*defensor, atacante.getAtaque());
        bool sobrevive = !morreCom(atacante, defensor->getAtaque());
        if (!mata || !sobrevive) {
            continue;
        }
        if (escolhido == NENHUMA
            || defensor->getAtaque() > mesaInimiga.criaturaEm(escolhido)->getAtaque()) {
            escolhido = i;
        }
    }
    return escolhido;
}

bool JogadorIA::morreCom(const Criatura& criatura, int dano) const
{
    if (dano <= 0 || criatura.estaProtegida()) {
        return false;
    }
    return dano >= criatura.getVida();
}
