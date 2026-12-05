#include "TelaSelecaoHeroi.h"

#include "Estilo.h"

#include "modelo/Heroi.h"
#include "modelo/Tesouro.h"
#include "persistencia/Catalogo.h"

#include <QButtonGroup>
#include <QFrame>
#include <QGridLayout>
#include <QIcon>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QSize>
#include <QVBoxLayout>

#include <vector>

// ------------------- CONSTANTES --- //

// Cabe "Poder: 5 de dano (custa 5 Dracmas)" em Nunito Bold ao lado do retrato de 72 px
const int LARGURA_BOTAO_HEROI = 340;
const int ALTURA_BOTAO_HEROI = 96;
const int TAMANHO_ICONE_HEROI = 72;
const int TAMANHO_TITULO = 30;
const int TAMANHO_CABECALHO = 20;
const int QUANTIDADE_COLUNAS = 3;
const int LINHA_CABECALHO = 0;
const int LINHA_IDENTIDADE = 1;
const int PRIMEIRA_LINHA_HEROIS = 2;
const int ESPACO_GRADE = 16;
const int MARGEM_PAINEL = 28;

// ------------------- CONSTRUTOR --- //

TelaSelecaoHeroi::TelaSelecaoHeroi(const Catalogo& catalogo, QWidget* parent)
    : TelaComFundo(parent),
      catalogo(catalogo),
      grupoHerois(new QButtonGroup(this))
{
    QLabel* titulo = new QLabel("Escolha seu herói");
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet(estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_TITULO));
    QLabel* dica = new QLabel("A IA recebe um personagem sorteado.");
    dica->setAlignment(Qt::AlignCenter);

    QGridLayout* grade = new QGridLayout;
    grade->setSpacing(ESPACO_GRADE);

    std::vector<ClasseHeroi> classes;
    classes.push_back(ClasseHeroi::Deus);
    classes.push_back(ClasseHeroi::Semideus);
    classes.push_back(ClasseHeroi::Tita);
    for (int i = 0; i < static_cast<int>(classes.size()); i++) {
        QLabel* cabecalho = new QLabel(nomeDaClasse(classes[i]));
        cabecalho->setStyleSheet(estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_CABECALHO) + " color: "
                                 + corDaClasse(classes[i]).name() + ";");
        QLabel* identidade = new QLabel(identidadeDaClasse(classes[i]));
        identidade->setStyleSheet("font-style: italic;");
        grade->addWidget(cabecalho, LINHA_CABECALHO, colunaDaClasse(classes[i]), Qt::AlignCenter);
        grade->addWidget(identidade, LINHA_IDENTIDADE, colunaDaClasse(classes[i]), Qt::AlignCenter);
    }

    // Cada coluna cresce para baixo conforme aparecem herois daquela classe
    std::vector<int> proximaLinha(QUANTIDADE_COLUNAS, PRIMEIRA_LINHA_HEROIS);
    for (int i = 0; i < catalogo.quantidadeHerois(); i++) {
        const Heroi& heroi = catalogo.heroiEm(i);
        int coluna = colunaDaClasse(heroi.getClasse());
        QPushButton* botao = criarBotaoHeroi(heroi);
        grupoHerois->addButton(botao, i);
        grade->addWidget(botao, proximaLinha[coluna], coluna);
        proximaLinha[coluna]++;
    }

    QPushButton* botaoVoltar = new QPushButton("Voltar");

    QFrame* painel = novoPainel();
    QVBoxLayout* conteudo = new QVBoxLayout(painel);
    conteudo->setContentsMargins(MARGEM_PAINEL, MARGEM_PAINEL, MARGEM_PAINEL, MARGEM_PAINEL);
    conteudo->addWidget(titulo);
    conteudo->addWidget(dica);
    conteudo->addSpacing(ESPACO_GRADE);
    conteudo->addLayout(grade);
    conteudo->addSpacing(ESPACO_GRADE);
    conteudo->addWidget(botaoVoltar, 0, Qt::AlignHCenter);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addStretch();
    layout->addWidget(painel, 0, Qt::AlignHCenter);
    layout->addStretch();

    connect(grupoHerois, &QButtonGroup::idClicked, this, &TelaSelecaoHeroi::heroiClicado);
    connect(botaoVoltar, &QPushButton::clicked, this, &TelaSelecaoHeroi::voltarPedido);
}

// ------------------- SLOTS --- //

void TelaSelecaoHeroi::heroiClicado(int indice)
{
    emit heroiEscolhido(QString::fromStdString(catalogo.heroiEm(indice).getPersonagem()));
}

// ------------------- AUXILIARES --- //

QPushButton* TelaSelecaoHeroi::criarBotaoHeroi(const Heroi& heroi)
{
    QString texto = QString::fromStdString(heroi.getPersonagem()) + "\nVida " + QString::number(heroi.getVida())
                  + " · Escudo " + QString::number(heroi.getEscudo()) + "\nPoder: "
                  + QString::number(heroi.getDanoPoder()) + " de dano (custa "
                  + QString::fromStdString(textoDracmas(heroi.getCustoPoder())) + ")";
    QPushButton* botao = new QPushButton(texto);
    botao->setFixedSize(LARGURA_BOTAO_HEROI, ALTURA_BOTAO_HEROI);
    botao->setStyleSheet(estiloDoHeroi(heroi.getClasse(), false));
    botao->setCursor(Qt::PointingHandCursor);

    // Sem arte no .qrc o botao fica so com a cor da classe (placeholder), sem moldura
    QPixmap retrato = retratoComMoldura(caminhoArteHeroi(heroi.getPersonagem()), TAMANHO_ICONE_HEROI);
    if (!retrato.isNull()) {
        botao->setIcon(QIcon(retrato));
        botao->setIconSize(QSize(TAMANHO_ICONE_HEROI, TAMANHO_ICONE_HEROI));
    }
    return botao;
}

int TelaSelecaoHeroi::colunaDaClasse(ClasseHeroi classe) const
{
    switch (classe) {
    case ClasseHeroi::Deus:     return 0;
    case ClasseHeroi::Semideus: return 1;
    case ClasseHeroi::Tita:     return 2;
    }
    return 0;
}

// ------------------- FUNDO --- //

QString TelaSelecaoHeroi::caminhoDoFundo() const
{
    return CAMINHO_FUNDO_OLIMPO;
}

int TelaSelecaoHeroi::opacidadeDoVeu() const
{
    return VEU_OLIMPO;
}
