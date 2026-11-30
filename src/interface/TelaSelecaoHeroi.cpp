#include "TelaSelecaoHeroi.h"

#include "Estilo.h"

#include "modelo/Heroi.h"
#include "modelo/Tesouro.h"
#include "persistencia/Catalogo.h"

#include <QButtonGroup>
#include <QFile>
#include <QGridLayout>
#include <QIcon>
#include <QLabel>
#include <QPushButton>
#include <QSize>
#include <QVBoxLayout>

#include <vector>

// ------------------- CONSTANTES --- //

const int LARGURA_BOTAO_HEROI = 300;
const int ALTURA_BOTAO_HEROI = 96;
const int TAMANHO_ICONE_HEROI = 72;
const int TAMANHO_TITULO = 30;
const int TAMANHO_CABECALHO = 20;
const int QUANTIDADE_COLUNAS = 3;
const int LINHA_CABECALHO = 0;
const int LINHA_IDENTIDADE = 1;
const int PRIMEIRA_LINHA_HEROIS = 2;
const int ESPACO_GRADE = 16;

// ------------------- AUXILIARES DO ARQUIVO --- //

/* Identidade de cada classe (secao 6 do documento de projeto) */
QString identidadeDaClasse(ClasseHeroi classe)
{
    switch (classe) {
    case ClasseHeroi::Deus:     return "Dano direto e cura; cartas caras e fortes";
    case ClasseHeroi::Semideus: return "Ataques rápidos e buffs baratos";
    case ClasseHeroi::Tita:     return "Defesa e controle da renda do adversário";
    }
    return "";
}

// ------------------- CONSTRUTOR --- //

TelaSelecaoHeroi::TelaSelecaoHeroi(const Catalogo& catalogo, QWidget* parent)
    : QWidget(parent),
      catalogo(catalogo),
      grupoHerois(new QButtonGroup(this))
{
    QLabel* titulo = new QLabel("Escolha seu herói");
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-weight: bold; font-size: " + QString::number(TAMANHO_TITULO) + "px;");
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
        cabecalho->setStyleSheet("font-weight: bold; font-size: " + QString::number(TAMANHO_CABECALHO)
                                 + "px; color: " + corDaClasse(classes[i]).name() + ";");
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

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addStretch();
    layout->addWidget(titulo);
    layout->addWidget(dica);
    layout->addSpacing(ESPACO_GRADE);
    layout->addLayout(grade);
    layout->addSpacing(ESPACO_GRADE);
    layout->addWidget(botaoVoltar, 0, Qt::AlignHCenter);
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

    QString caminho = caminhoArteHeroi(heroi.getPersonagem());
    if (QFile::exists(caminho)) {
        botao->setIcon(QIcon(caminho));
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
