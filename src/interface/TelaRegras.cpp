#include "TelaRegras.h"

#include "Estilo.h"

#include "modelo/Alvo.h"
#include "modelo/Atributos.h"
#include "modelo/EventoBatalha.h"
#include "modelo/Heroi.h"
#include "modelo/Tesouro.h"
#include "persistencia/Catalogo.h"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include <vector>

// ------------------- CONSTANTES --- //

const int TAMANHO_TITULO = 30;
const int TAMANHO_SUBTITULO = 15;
const int TAMANHO_TITULO_BLOCO = 17;
const int TAMANHO_TEXTO = 14;
const int COLUNAS_DA_GRADE = 3;
const int ESPACO_GRADE = 14;
const int MARGEM_BLOCO = 14;
const int MARGEM_PAINEL = 24;
const char* const COR_TITULO_BLOCO = "#c9a13b";
const char* const ESTILO_BLOCO = "QFrame#bloco { background-color: #262d40; border-radius: 10px; }";

// ------------------- TEXTOS (SECAO 5 DO DOCUMENTO DE PROJETO) --- //

const char* const TEXTO_OBJETIVO =
    "Zere a vida do herói adversário antes que ele zere a sua. O escudo do herói apanha primeiro; "
    "só depois a vida.<br><br>"
    "Desistir, na aba Opções da partida, conta como derrota. O Olimpo não aceita devolução.";

const char* const TEXTO_DRACMAS =
    "Dracma é a moeda do jogo: paga as cartas e o poder do herói.<br><br>"
    "No início do seu turno você recebe a <b>renda</b>: 1 Dracma no primeiro turno, 1 a mais em cada "
    "turno seguinte, até 6. O <b>estoque</b> guarda no máximo 10; o que passar disso se perde.<br><br>"
    "Quem joga em segundo ganha 1 ou 2 Dracmas de consolação, uma vez só.";

const char* const TEXTO_TURNO =
    "No começo do turno você compra 1 carta. Depois, em qualquer ordem: jogue cartas, ataque com as "
    "suas criaturas e use o poder do herói (1 vez por turno).<br><br>"
    "O turno acaba no botão <b>Encerrar turno</b> ou quando o relógio de 60 s zera, para você e para a IA. "
    "Sem pressa? Desligue o relógio na aba Opções.<br><br>"
    "Mão: até 10 cartas (a 11ª vai direto para o descarte). Mesa: até 7 criaturas de cada lado. "
    "Acabou o deck? O descarte é embaralhado e vira deck.";

const char* const TEXTO_COMBATE =
    "<b>Mulligan:</b> cada lado começa com 3 cartas e pode trocar as que não quiser, antes do primeiro "
    "turno.<br><br>"
    "<b>Combate:</b> clique na sua criatura e depois no alvo. Atacante e defensor causam dano um no outro. "
    "Criatura recém-jogada espera um turno para atacar, e cada uma ataca 1 vez por turno. "
    "Com vida 0, vai para o descarte; o dano fica até alguém curar.";

const char* const TEXTO_PALAVRAS =
    "<b>Provocar:</b> os inimigos têm de destruí-la antes de atacar qualquer outro alvo.<br>"
    "<b>Investida:</b> ataca no turno em que entra.<br>"
    "<b>Proteção:</b> ignora o primeiro dano.<br><br>"
    "Os <b>gatilhos</b> dizem quando o efeito acontece: ao jogar (feitiços), ao entrar em campo, ao morrer "
    "ou enquanto a criatura estiver na mesa.<br><br>"
    "Passe o mouse sobre uma carta para ler o efeito dela.";

// ------------------- AUXILIARES DO ARQUIVO --- //

/* Um exemplo de balao com a cor do jogo, seguido do que ele significa */
QString exemploDeBalao(const EventoBatalha& evento, const QString& significado)
{
    return "<b style='color: " + corDoEvento(evento.getTipo()).name() + ";'>"
           + QString::fromStdString(evento.texto()).toHtmlEscaped() + "</b> " + significado;
}

/* Legenda dos 5 baloes da partida; o texto de cada um vem do proprio EventoBatalha */
QString legendaDosBaloes()
{
    return "<br><br><b>Balões:</b> "
           + exemploDeBalao(EventoBatalha(Alvo(), TipoEventoBatalha::DanoVida, 3), "vida") + " · "
           + exemploDeBalao(EventoBatalha(Alvo(), TipoEventoBatalha::DanoEscudo, 2), "escudo") + " · "
           + exemploDeBalao(EventoBatalha(Alvo(), TipoEventoBatalha::Cura, 2), "cura") + " · "
           + exemploDeBalao(EventoBatalha(Alvo(), Atributos(2, 0)), "bônus") + " · "
           + exemploDeBalao(EventoBatalha(Alvo(), TipoEventoBatalha::ProtecaoPerdida, 0), "(golpe absorvido)");
}

// ------------------- CONSTRUTOR --- //

TelaRegras::TelaRegras(const Catalogo& catalogo, QWidget* parent)
    : TelaComFundo(parent),
      catalogo(catalogo)
{
    QLabel* titulo = new QLabel("Como jogar");
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet(estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_TITULO));
    QLabel* subtitulo = new QLabel("O manual que ninguém leu, em seis partes.");
    subtitulo->setAlignment(Qt::AlignCenter);
    subtitulo->setStyleSheet(estiloDaFonte(PapelDaFonte::Subtitulo, TAMANHO_SUBTITULO));

    std::vector<QWidget*> blocos;
    blocos.push_back(criarBloco("1. Objetivo", TEXTO_OBJETIVO));
    blocos.push_back(criarBloco("2. Dracmas, renda e estoque", TEXTO_DRACMAS));
    blocos.push_back(criarBloco("3. Turno e relógio", TEXTO_TURNO));
    blocos.push_back(criarBloco("4. Mulligan e combate", QString(TEXTO_COMBATE) + legendaDosBaloes()));
    blocos.push_back(criarBloco("5. Palavras-chave e gatilhos", TEXTO_PALAVRAS));
    blocos.push_back(criarBloco("6. As três classes", textoDasClasses()));

    QGridLayout* grade = new QGridLayout;
    grade->setSpacing(ESPACO_GRADE);
    for (int i = 0; i < static_cast<int>(blocos.size()); i++) {
        grade->addWidget(blocos[i], i / COLUNAS_DA_GRADE, i % COLUNAS_DA_GRADE);
    }

    QPushButton* botaoVoltar = new QPushButton("Voltar");

    // Titulo, blocos e botao num painel escuro sobre o Olimpo
    QFrame* painel = novoPainel();
    QVBoxLayout* conteudo = new QVBoxLayout(painel);
    conteudo->setContentsMargins(MARGEM_PAINEL, MARGEM_PAINEL, MARGEM_PAINEL, MARGEM_PAINEL);
    conteudo->addWidget(titulo);
    conteudo->addWidget(subtitulo);
    conteudo->addSpacing(ESPACO_GRADE);
    conteudo->addLayout(grade);
    conteudo->addSpacing(ESPACO_GRADE);
    conteudo->addWidget(botaoVoltar, 0, Qt::AlignHCenter);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addStretch();
    layout->addWidget(painel);
    layout->addStretch();

    connect(botaoVoltar, &QPushButton::clicked, this, &TelaRegras::voltarPedido);
}

// ------------------- MONTAGEM --- //

QWidget* TelaRegras::criarBloco(const QString& titulo, const QString& texto) const
{
    QFrame* bloco = new QFrame;
    bloco->setObjectName("bloco");
    bloco->setStyleSheet(ESTILO_BLOCO);

    QLabel* rotuloTitulo = new QLabel(titulo);
    rotuloTitulo->setStyleSheet(QString("color: ") + COR_TITULO_BLOCO + "; "
                                + estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_TITULO_BLOCO));
    QLabel* rotuloTexto = new QLabel(texto);
    rotuloTexto->setTextFormat(Qt::RichText);
    rotuloTexto->setWordWrap(true);
    rotuloTexto->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    rotuloTexto->setStyleSheet(estiloDaFonte(PapelDaFonte::Texto, TAMANHO_TEXTO));

    QVBoxLayout* layout = new QVBoxLayout(bloco);
    layout->setContentsMargins(MARGEM_BLOCO, MARGEM_BLOCO, MARGEM_BLOCO, MARGEM_BLOCO);
    layout->addWidget(rotuloTitulo);
    layout->addWidget(rotuloTexto, 1);
    return bloco;
}

/* Um heroi de cada classe basta: os personagens de uma classe tem os mesmos numeros (RN14) */
QString TelaRegras::textoDasClasses() const
{
    std::vector<ClasseHeroi> classes;
    classes.push_back(ClasseHeroi::Deus);
    classes.push_back(ClasseHeroi::Semideus);
    classes.push_back(ClasseHeroi::Tita);

    QString texto;
    for (int c = 0; c < static_cast<int>(classes.size()); c++) {
        for (int i = 0; i < catalogo.quantidadeHerois(); i++) {
            const Heroi& heroi = catalogo.heroiEm(i);
            if (heroi.getClasse() != classes[c]) {
                continue;
            }
            texto += "<b style='color: " + corDaClasse(classes[c]).name() + ";'>" + nomeDaClasse(classes[c])
                   + "</b>: vida " + QString::number(heroi.getVida()) + ", escudo "
                   + QString::number(heroi.getEscudo()) + "; poder de " + QString::number(heroi.getDanoPoder())
                   + " de dano por " + QString::fromStdString(textoDracmas(heroi.getCustoPoder())) + ".<br><i>"
                   + identidadeDaClasse(classes[c]) + ".</i><br><br>";
            break;
        }
    }
    texto += "Os três heróis de uma classe só mudam o nome e a arte.";
    return texto;
}

// ------------------- FUNDO --- //

QString TelaRegras::caminhoDoFundo() const
{
    return CAMINHO_FUNDO_OLIMPO;
}

int TelaRegras::opacidadeDoVeu() const
{
    return VEU_OLIMPO;
}
