#include "TelaMenu.h"

#include "DialogoManual.h"
#include "Estilo.h"
#include "RotuloClicavel.h"

#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include <vector>

// ------------------- CONSTANTES --- //

const int TAMANHO_TITULO = 64;
const int TAMANHO_SUBTITULO = 16;
const int TAMANHO_TEXTO_BOTAO = 16;
const int LARGURA_BOTAO = 260;
const int ALTURA_BOTAO = 48;
const int ESPACO_ENTRE_BOTOES = 14;
const int ESPACO_ANTES_DOS_BOTOES = 40;
const int MARGEM_HORIZONTAL_PAINEL = 48;
const int MARGEM_VERTICAL_PAINEL = 32;
const char* const COR_TITULO = "#c9a13b";

// ------------------- CONSTRUTOR --- //

TelaMenu::TelaMenu(QWidget* parent)
    : TelaComFundo(parent)
{
    QLabel* titulo = new QLabel("MITOMAGIA");
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet(QString("color: ") + COR_TITULO + "; "
                          + estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_TITULO));

    // Parece um texto comum (sem cursor de mao); o clique abre O Manual
    RotuloClicavel* subtitulo = new RotuloClicavel("Deuses, semideuses e titãs. E parece que ninguém leu o manual.");
    subtitulo->setAlignment(Qt::AlignCenter);
    subtitulo->setStyleSheet(estiloDaFonte(PapelDaFonte::Subtitulo, TAMANHO_SUBTITULO));

    QPushButton* botaoJogar = new QPushButton("Jogar");
    QPushButton* botaoRegras = new QPushButton("Regras");
    QPushButton* botaoHistorico = new QPushButton("Histórico");
    QPushButton* botaoSair = new QPushButton("Sair");
    std::vector<QPushButton*> botoes;
    botoes.push_back(botaoJogar);
    botoes.push_back(botaoRegras);
    botoes.push_back(botaoHistorico);
    botoes.push_back(botaoSair);

    // Titulo, subtitulo e botoes num painel escuro no centro, sobre o ceu do Olimpo
    QFrame* painel = novoPainel();
    QVBoxLayout* conteudo = new QVBoxLayout(painel);
    conteudo->setContentsMargins(MARGEM_HORIZONTAL_PAINEL, MARGEM_VERTICAL_PAINEL, MARGEM_HORIZONTAL_PAINEL,
                                 MARGEM_VERTICAL_PAINEL);
    conteudo->addWidget(titulo);
    conteudo->addWidget(subtitulo);
    conteudo->addSpacing(ESPACO_ANTES_DOS_BOTOES);
    for (int i = 0; i < static_cast<int>(botoes.size()); i++) {
        if (i > 0) {
            conteudo->addSpacing(ESPACO_ENTRE_BOTOES);
        }
        // Folha de estilo do proprio botao: soma-se a da janela e so troca a fonte
        botoes[i]->setStyleSheet(estiloDaFonte(PapelDaFonte::TextoNegrito, TAMANHO_TEXTO_BOTAO));
        botoes[i]->setFixedSize(LARGURA_BOTAO, ALTURA_BOTAO);
        conteudo->addWidget(botoes[i], 0, Qt::AlignHCenter);
    }

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addStretch();
    layout->addWidget(painel, 0, Qt::AlignHCenter);
    layout->addStretch();

    // Sinal ligado a sinal: o clique vira o pedido da tela
    connect(botaoJogar, &QPushButton::clicked, this, &TelaMenu::jogarPedido);
    connect(botaoRegras, &QPushButton::clicked, this, &TelaMenu::regrasPedido);
    connect(botaoHistorico, &QPushButton::clicked, this, &TelaMenu::historicoPedido);
    connect(botaoSair, &QPushButton::clicked, this, &TelaMenu::sairPedido);
    connect(subtitulo, &RotuloClicavel::clicado, this, &TelaMenu::abrirManual);
}

// ------------------- SLOTS --- //

void TelaMenu::abrirManual()
{
    DialogoManual manual(this);
    manual.exec();
}

// ------------------- FUNDO --- //

QString TelaMenu::caminhoDoFundo() const
{
    return CAMINHO_FUNDO_OLIMPO;
}

int TelaMenu::opacidadeDoVeu() const
{
    return VEU_OLIMPO;
}
