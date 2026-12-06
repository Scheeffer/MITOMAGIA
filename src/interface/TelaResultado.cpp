#include "TelaResultado.h"

#include "Estilo.h"

#include "modelo/Heroi.h"
#include "modelo/Jogador.h"
#include "modelo/Partida.h"

#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

// ------------------- CONSTANTES --- //

const int TAMANHO_TITULO = 72;
const int TAMANHO_CONFRONTO = 22;
const int TAMANHO_RESUMO = 17;
const int ESPACO = 24;
const int MARGEM_HORIZONTAL_PAINEL = 56;
const int MARGEM_VERTICAL_PAINEL = 32;
const char* const COR_VITORIA = "#ffd400";
const char* const COR_DERROTA = "#e0524a";
const int TAMANHO_FRASE_ESPECIAL = 20;
const char* const COR_FRASE_ESPECIAL = "#f3d58a";
const char* const FRASE_SEM_PERDER_VIDA = "Nem Aquiles foi tão invulnerável";
const char* const FRASE_DESISTENCIA_RAPIDA = "Nem Ícaro caiu tão rápido";
const int PRIMEIRO_TURNO = 1;
const int SEGUNDO_TURNO = 2;

// ------------------- AUXILIARES DO ARQUIVO --- //

/* "Zeus (Deus)" */
QString descricaoDoHeroi(const Heroi& heroi)
{
    return QString::fromStdString(heroi.getPersonagem()) + " (" + nomeDaClasse(heroi.getClasse()) + ")";
}

/* Easter egg 2: venceu e o heroi terminou com a vida cheia (o escudo pode ter caido) */
bool venceuSemPerderVida(const Partida& partida)
{
    const Heroi& heroi = partida.getHumano().getHeroi();
    return partida.getResultado() == ResultadoPartida::Vitoria && heroi.getVida() == heroi.getVidaMaxima();
}

/* Easter egg 3: desistiu (perdeu com o heroi vivo) antes de terminar o primeiro turno dele. Isso vale no
   turno 1 (o dele, ou o da IA, se ela comecou) e no turno 2 se o 2 for o dele (a IA comecou) */
bool desistiuNoPrimeiroTurno(const Partida& partida)
{
    bool desistiu = partida.getResultado() == ResultadoPartida::Derrota
                 && partida.getHumano().getHeroi().getVida() > 0;
    bool primeiroTurnoDoHumano = partida.getTurno() == PRIMEIRO_TURNO
                              || (partida.getTurno() == SEGUNDO_TURNO && partida.ehVezDoHumano());
    return desistiu && primeiroTurnoDoHumano;
}

// ------------------- CONSTRUTOR --- //

TelaResultado::TelaResultado(QWidget* parent)
    : TelaComFundo(parent),
      partida(nullptr),
      titulo(new QLabel),
      fraseEspecial(new QLabel),
      confronto(new QLabel),
      resumo(new QLabel)
{
    titulo->setAlignment(Qt::AlignCenter);
    fraseEspecial->setAlignment(Qt::AlignCenter);
    fraseEspecial->setStyleSheet(QString("color: ") + COR_FRASE_ESPECIAL + "; "
                                 + estiloDaFonte(PapelDaFonte::Subtitulo, TAMANHO_FRASE_ESPECIAL));
    fraseEspecial->hide();
    confronto->setAlignment(Qt::AlignCenter);
    confronto->setStyleSheet(estiloDaFonte(PapelDaFonte::TextoNegrito, TAMANHO_CONFRONTO));
    resumo->setAlignment(Qt::AlignCenter);
    resumo->setStyleSheet(estiloDaFonte(PapelDaFonte::Texto, TAMANHO_RESUMO));

    QPushButton* botaoVoltar = new QPushButton("Voltar ao menu");

    QFrame* painel = novoPainel();
    QVBoxLayout* conteudo = new QVBoxLayout(painel);
    conteudo->setContentsMargins(MARGEM_HORIZONTAL_PAINEL, MARGEM_VERTICAL_PAINEL, MARGEM_HORIZONTAL_PAINEL,
                                 MARGEM_VERTICAL_PAINEL);
    conteudo->addWidget(titulo);
    conteudo->addWidget(fraseEspecial);
    conteudo->addWidget(confronto);
    conteudo->addSpacing(ESPACO);
    conteudo->addWidget(resumo);
    conteudo->addSpacing(ESPACO);
    conteudo->addWidget(botaoVoltar, 0, Qt::AlignHCenter);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addStretch();
    layout->addWidget(painel, 0, Qt::AlignHCenter);
    layout->addStretch();

    connect(botaoVoltar, &QPushButton::clicked, this, &TelaResultado::voltarAoMenuPedido);
}

// ------------------- PARTIDA --- //

void TelaResultado::mostrar(Partida* novaPartida)
{
    partida = novaPartida;
    if (partida == nullptr) {
        return;
    }
    const Jogador& humano = partida->getHumano();
    const Jogador& ia = partida->getIA();
    bool venceu = partida->getResultado() == ResultadoPartida::Vitoria;

    titulo->setText(venceu ? "Vitória!" : "Derrota!");
    titulo->setStyleSheet(estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_TITULO) + " color: "
                          + (venceu ? COR_VITORIA : COR_DERROTA) + ";");
    if (venceuSemPerderVida(*partida)) {
        fraseEspecial->setText(FRASE_SEM_PERDER_VIDA);
    } else if (desistiuNoPrimeiroTurno(*partida)) {
        fraseEspecial->setText(FRASE_DESISTENCIA_RAPIDA);
    } else {
        fraseEspecial->setText("");
    }
    fraseEspecial->setVisible(!fraseEspecial->text().isEmpty());
    confronto->setText(descricaoDoHeroi(humano.getHeroi()) + "  x  " + descricaoDoHeroi(ia.getHeroi()));
    resumo->setText("Turnos: " + QString::number(partida->getTurno())
                    + "\nDano causado: você " + QString::number(humano.getDanoCausado()) + " · IA "
                    + QString::number(ia.getDanoCausado())
                    + "\nCartas jogadas: você " + QString::number(humano.getCartasJogadas()) + " · IA "
                    + QString::number(ia.getCartasJogadas())
                    + "\n\nSemente: " + QString::number(partida->getSemente())
                    + " (rode com --semente " + QString::number(partida->getSemente()) + " para repetir)");
}

void TelaResultado::desligar()
{
    partida = nullptr;
}

// ------------------- FUNDO --- //

QString TelaResultado::caminhoDoFundo() const
{
    return CAMINHO_FUNDO_OLIMPO;
}

int TelaResultado::opacidadeDoVeu() const
{
    return VEU_OLIMPO;
}
