#ifndef JOGADORIA_H
#define JOGADORIA_H

#include "Alvo.h"
#include "Jogador.h"

class Carta;
class Criatura;

// ------------------- JOGADOR IA --- //
// Decide as jogadas por regras fixas (RN32) e executa UMA acao por chamada
// (DP05), para a interface dar a pausa entre jogadas com um QTimer.
// Usa apenas os metodos publicos da Partida, como a interface: as regras
// continuam validadas num lugar so. Nao olha a mao do adversario (RN33).
// Ordem de prioridade:
//   1) joga a carta mais cara que pode pagar;
//   2) usa o poder se sobrar Dracma;
//   3) ataca: Provocar primeiro, depois troca vantajosa, senao o heroi.

class JogadorIA : public Jogador
{
public:
    JogadorIA(const std::string& nome, const Heroi& heroi);

    /* Executa a proxima acao do turno; false quando nao ha mais nada a fazer */
    bool executarProximaAcao(Partida& partida) override;

    /* Troca as cartas caras demais para o inicio da partida */
    void fazerMulligan(Partida& partida) override;

    bool controladoPorIA() const override;

private:
    const int CUSTO_MINIMO_TROCA = 5;
    const int ATAQUE_AO_HEROI = -1;
    const int NENHUMA = -1;

    // ------------------- ESCOLHAS --- //

    /* Indice da carta mais cara jogavel (ou NENHUMA); preenche o alvo escolhido */
    int escolherCarta(Partida& partida, Alvo& alvoEscolhido);

    /* Alvo para o efeito da carta que exige escolha (Alvo() se nao houver bom alvo) */
    Alvo escolherAlvo(Partida& partida, const Carta& carta);

    /* Atacante e defensor do proximo ataque (defensor = ATAQUE_AO_HEROI para o heroi) */
    bool escolherAtaque(Partida& partida, int& atacante, int& defensor);

    // ------------------- AUXILIARES --- //

    /* Criatura inimiga que morre com o dano (a de maior ataque); senao heroi ou criatura */
    Alvo alvoParaDano(Jogador& inimigo, int dano, bool podeSerHeroi);

    /* Heroi ferido; senao a criatura aliada mais ferida; senao nenhum */
    Alvo alvoParaCura();

    /* Criatura aliada de maior ataque */
    Alvo alvoParaBuff();

    /* Indice da criatura inimiga com Provocar de menor vida */
    int provocarMaisFraco(const Mesa& mesaInimiga) const;

    /* Indice da criatura inimiga que o atacante mata sem morrer (a de maior ataque) */
    int trocaVantajosa(const Criatura& atacante, const Mesa& mesaInimiga) const;

    /* true se o dano destroi a criatura (considera a Protecao) */
    bool morreCom(const Criatura& criatura, int dano) const;
};

#endif // JOGADORIA_H
