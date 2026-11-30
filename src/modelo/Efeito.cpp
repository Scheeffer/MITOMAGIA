#include "Efeito.h"

#include "Alvo.h"
#include "Criatura.h"
#include "Heroi.h"
#include "Jogador.h"
#include "LogPartida.h"
#include "ModificadorRenda.h"
#include "Partida.h"
#include "Tesouro.h"

// ------------------- CONSTRUTORES (SOBRECARGA) --- //

Efeito::Efeito(TipoEfeito tipo, int valor, Gatilho gatilho, TipoAlvo alvo, int duracao)
    : tipo(tipo),
      valor(valor),
      bonus(),
      gatilho(gatilho),
      alvo(alvo),
      duracao(duracao)
{
}

Efeito::Efeito(const Atributos& bonus, Gatilho gatilho, TipoAlvo alvo)
    : tipo(TipoEfeito::Buff),
      valor(0),
      bonus(bonus),
      gatilho(gatilho),
      alvo(alvo),
      duracao(0)
{
}

// ------------------- APLICACAO --- //

/* Primeiro resolve quem recebe o efeito (pelo TipoAlvo), depois aplica pelo TipoEfeito */
void Efeito::aplicar(Partida& partida, Jogador& dono, const Alvo& alvoEscolhido,
                     const Criatura* origem) const
{
    Jogador& adversario = partida.adversarioDe(dono);
    LogPartida& log = partida.getLog();

    Alvo destino = alvoEscolhido;
    switch (alvo) {
    case TipoAlvo::ProprioHeroi:
        destino = Alvo(dono.getHeroi());
        break;
    case TipoAlvo::HeroiInimigo:
        destino = Alvo(adversario.getHeroi());
        break;
    case TipoAlvo::Nenhum:
        destino = Alvo();
        break;
    case TipoAlvo::Escolhido:
    case TipoAlvo::CriaturaEscolhida:
    case TipoAlvo::CriaturaAliada:
        break;
    }

    switch (tipo) {
    case TipoEfeito::Dano:
        if (destino.ehValido()) {
            // A estatistica soma so o dano efetivo; o log mostra o dano da carta
            dono.registrarDanoCausado(destino.receberDano(valor));
            log.registrar("  " + destino.descricao() + " recebe " + std::to_string(valor) + " de dano");
        }
        break;
    case TipoEfeito::Cura:
        if (destino.ehValido()) {
            int vidaAntes = vidaDoAlvo(destino);
            destino.curar(valor);
            int recuperado = vidaDoAlvo(destino) - vidaAntes;
            log.registrar("  " + destino.descricao() + " recupera " + std::to_string(recuperado) + " de vida");
        }
        break;
    case TipoEfeito::ComprarCarta:
        for (int i = 0; i < valor; i++) {
            partida.comprarCarta(dono);
        }
        break;
    case TipoEfeito::GanharDracmas: {
        // O estoque tem limite: o log mostra o que entrou de fato
        int estoqueAntes = dono.getTesouro().getEstoque();
        dono.getTesouro().receber(valor);
        int ganho = dono.getTesouro().getEstoque() - estoqueAntes;
        log.registrar("  " + dono.getNome() + " ganha " + textoDracmas(ganho));
        break;
    }
    case TipoEfeito::Buff:
        if (destino.ehCriatura()) {
            destino.getCriatura()->aplicarBuff(bonus);
            log.registrar("  " + destino.descricao() + " fica mais forte");
        }
        break;
    case TipoEfeito::AumentarRenda:
        if (origem != nullptr) {
            dono.getTesouro().adicionarModificador(ModificadorRenda(valor, origem));
        } else {
            dono.getTesouro().adicionarModificador(ModificadorRenda(valor, duracao));
        }
        log.registrar("  " + dono.getNome() + ": renda +" + std::to_string(valor));
        break;
    case TipoEfeito::RoubarDracmas: {
        int roubado = adversario.getTesouro().retirar(valor);
        dono.getTesouro().receber(roubado);
        log.registrar("  " + dono.getNome() + " rouba " + textoDracmas(roubado));
        break;
    }
    case TipoEfeito::ReduzirRenda:
        if (origem != nullptr) {
            adversario.getTesouro().adicionarModificador(ModificadorRenda(-valor, origem));
        } else {
            adversario.getTesouro().adicionarModificador(ModificadorRenda(-valor, duracao));
        }
        log.registrar("  " + adversario.getNome() + ": renda -" + std::to_string(valor));
        break;
    }
}

bool Efeito::precisaDeAlvo() const
{
    return alvo == TipoAlvo::Escolhido
        || alvo == TipoAlvo::CriaturaEscolhida
        || alvo == TipoAlvo::CriaturaAliada;
}

/* Alvos fixos (proprio heroi, heroi inimigo, nenhum) nao dependem da escolha */
bool Efeito::alvoEhValido(const Partida& partida, const Jogador& dono, const Alvo& alvoEscolhido) const
{
    switch (alvo) {
    case TipoAlvo::Escolhido:
        return partida.alvoEstaEmJogo(alvoEscolhido);
    case TipoAlvo::CriaturaEscolhida:
        return alvoEscolhido.ehCriatura() && partida.alvoEstaEmJogo(alvoEscolhido);
    case TipoAlvo::CriaturaAliada:
        return alvoEscolhido.ehCriatura() && dono.getMesa().contem(alvoEscolhido.getCriatura());
    case TipoAlvo::ProprioHeroi:
    case TipoAlvo::HeroiInimigo:
    case TipoAlvo::Nenhum:
        return true;
    }
    return false;
}

/* Os herois estao sempre em jogo; criaturas dependem das mesas */
bool Efeito::existeAlvoValido(const Partida& partida, const Jogador& dono) const
{
    switch (alvo) {
    case TipoAlvo::CriaturaEscolhida:
        return !dono.getMesa().estaVazia() || !partida.adversarioDe(dono).getMesa().estaVazia();
    case TipoAlvo::CriaturaAliada:
        return !dono.getMesa().estaVazia();
    case TipoAlvo::Escolhido:
    case TipoAlvo::ProprioHeroi:
    case TipoAlvo::HeroiInimigo:
    case TipoAlvo::Nenhum:
        return true;
    }
    return false;
}

// ------------------- CONSULTA --- //

TipoEfeito Efeito::getTipo() const
{
    return tipo;
}

int Efeito::getValor() const
{
    return valor;
}

const Atributos& Efeito::getBonus() const
{
    return bonus;
}

Gatilho Efeito::getGatilho() const
{
    return gatilho;
}

TipoAlvo Efeito::getTipoAlvo() const
{
    return alvo;
}

int Efeito::getDuracao() const
{
    return duracao;
}

int Efeito::vidaDoAlvo(const Alvo& alvoEscolhido) const
{
    if (alvoEscolhido.ehHeroi()) {
        return alvoEscolhido.getHeroi()->getVida();
    }
    if (alvoEscolhido.ehCriatura()) {
        return alvoEscolhido.getCriatura()->getVida();
    }
    return 0;
}

// ------------------- TEXTO DA CARTA --- //

std::string Efeito::texto() const
{
    std::string corpo;
    std::string numero = std::to_string(valor);

    switch (tipo) {
    case TipoEfeito::Dano:
        corpo = "causa " + numero + " de dano " + textoDoAlvo();
        break;
    case TipoEfeito::Cura:
        corpo = "cura " + numero + " de vida " + textoDoAlvo();
        break;
    case TipoEfeito::ComprarCarta:
        corpo = "compra " + numero + (valor == 1 ? " carta" : " cartas");
        break;
    case TipoEfeito::GanharDracmas:
        corpo = "ganha " + textoDracmas(valor);
        break;
    case TipoEfeito::Buff:
        if (bonus.getVida() == 0) {
            corpo = "+" + std::to_string(bonus.getAtaque()) + " de ataque";
        } else if (bonus.getAtaque() == 0) {
            corpo = "+" + std::to_string(bonus.getVida()) + " de vida";
        } else {
            corpo = "+" + std::to_string(bonus.getAtaque()) + "/+" + std::to_string(bonus.getVida())
                  + " permanente";
        }
        corpo += " " + textoDoAlvo();
        break;
    case TipoEfeito::AumentarRenda:
        corpo = "+" + numero + " de renda";
        break;
    case TipoEfeito::RoubarDracmas:
        corpo = "rouba " + textoDracmas(valor) + " do adversário";
        break;
    case TipoEfeito::ReduzirRenda:
        corpo = "-" + numero + " de renda do adversário";
        break;
    }

    if ((tipo == TipoEfeito::AumentarRenda || tipo == TipoEfeito::ReduzirRenda) && duracao > 0) {
        corpo += " por " + std::to_string(duracao) + " turnos";
    }
    return textoDoGatilho() + corpo;
}

std::string Efeito::textoDoAlvo() const
{
    bool ehCura = tipo == TipoEfeito::Cura;
    switch (alvo) {
    case TipoAlvo::Escolhido:
        return ehCura ? "de um alvo" : "a um alvo";
    case TipoAlvo::CriaturaEscolhida:
        return ehCura ? "de uma criatura" : "a uma criatura";
    case TipoAlvo::CriaturaAliada:
        return "em uma criatura aliada";
    case TipoAlvo::ProprioHeroi:
        return ehCura ? "do seu herói" : "ao seu herói";
    case TipoAlvo::HeroiInimigo:
        return ehCura ? "do herói inimigo" : "ao herói inimigo";
    case TipoAlvo::Nenhum:
        return "";
    }
    return "";
}

std::string Efeito::textoDoGatilho() const
{
    switch (gatilho) {
    case Gatilho::AoJogar:
        return "";
    case Gatilho::AoEntrarEmCampo:
        return "Ao entrar em campo: ";
    case Gatilho::AoMorrer:
        return "Ao morrer: ";
    case Gatilho::EnquantoNaMesa:
        return "Enquanto estiver na mesa: ";
    }
    return "";
}

// ------------------- OPERADOR DE SAIDA --- //

std::ostream& operator<<(std::ostream& saida, const Efeito& efeito)
{
    saida << efeito.texto();
    return saida;
}
