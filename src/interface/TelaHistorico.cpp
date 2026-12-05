#include "TelaHistorico.h"

#include "Estilo.h"

#include "modelo/Heroi.h"
#include "persistencia/Catalogo.h"
#include "persistencia/Historico.h"

#include <QAbstractItemView>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QStringList>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

#include <vector>

// ------------------- CONSTANTES --- //

const int TAMANHO_TITULO = 30;
const int TAMANHO_TITULO_TABELA = 16;
const int ESPACO = 12;
const int MARGEM_EXTERNA = 36;
const int MARGEM_PAINEL = 20;

const int COLUNA_DATA = 0;
const int COLUNA_SEU_HEROI = 1;
const int COLUNA_CLASSE = 2;
const int COLUNA_HEROI_IA = 3;
const int COLUNA_RESULTADO = 4;
const int COLUNA_TURNOS = 5;

const int COLUNA_PERSONAGEM = 0;
const int COLUNA_CLASSE_HEROI = 1;
const int COLUNA_VITORIAS = 2;
const int COLUNA_DERROTAS = 3;

const int PESO_TABELA_PARTIDAS = 3;
const int PESO_TABELA_HEROIS = 2;

// ------------------- AUXILIARES DO ARQUIVO --- //

/* Titulo de uma tabela (Cinzel) */
QLabel* novoTituloDeTabela(const QString& texto)
{
    QLabel* rotulo = new QLabel(texto);
    rotulo->setStyleSheet(estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_TITULO_TABELA));
    return rotulo;
}

/* Celula so de leitura, centralizada */
QTableWidgetItem* novaCelula(const QString& texto)
{
    QTableWidgetItem* celula = new QTableWidgetItem(texto);
    celula->setTextAlignment(Qt::AlignCenter);
    return celula;
}

/* Tabela so de leitura, sem selecao, com as colunas ocupando a largura */
void configurarTabela(QTableWidget* tabela, const QStringList& cabecalhos)
{
    tabela->setColumnCount(cabecalhos.size());
    tabela->setHorizontalHeaderLabels(cabecalhos);
    tabela->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabela->setSelectionMode(QAbstractItemView::NoSelection);
    tabela->setFocusPolicy(Qt::NoFocus);
    tabela->verticalHeader()->setVisible(false);
    tabela->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

// ------------------- CONSTRUTOR --- //

TelaHistorico::TelaHistorico(const Historico& historico, const Catalogo& catalogo, QWidget* parent)
    : TelaComFundo(parent),
      historico(historico),
      catalogo(catalogo),
      tabelaPartidas(new QTableWidget),
      tabelaHerois(new QTableWidget),
      resumoClasses(new QLabel)
{
    QLabel* titulo = new QLabel("Histórico e estatísticas");
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet(estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_TITULO));

    QStringList cabecalhosPartidas;
    cabecalhosPartidas << "Data" << "Seu herói" << "Classe" << "Herói da IA" << "Resultado" << "Turnos";
    configurarTabela(tabelaPartidas, cabecalhosPartidas);

    QStringList cabecalhosHerois;
    cabecalhosHerois << "Herói" << "Classe" << "Vitórias" << "Derrotas";
    configurarTabela(tabelaHerois, cabecalhosHerois);

    resumoClasses->setAlignment(Qt::AlignCenter);

    QVBoxLayout* colunaPartidas = new QVBoxLayout;
    colunaPartidas->addWidget(novoTituloDeTabela("Partidas (mais recentes primeiro)"));
    colunaPartidas->addWidget(tabelaPartidas);
    QVBoxLayout* colunaHerois = new QVBoxLayout;
    colunaHerois->addWidget(novoTituloDeTabela("Por herói"));
    colunaHerois->addWidget(tabelaHerois);

    QHBoxLayout* tabelas = new QHBoxLayout;
    tabelas->addLayout(colunaPartidas, PESO_TABELA_PARTIDAS);
    tabelas->addSpacing(ESPACO);
    tabelas->addLayout(colunaHerois, PESO_TABELA_HEROIS);

    QPushButton* botaoVoltar = new QPushButton("Voltar");

    // Um painel escuro com tudo; nas margens, o Olimpo aparece em volta
    QFrame* painel = novoPainel();
    QVBoxLayout* conteudo = new QVBoxLayout(painel);
    conteudo->setContentsMargins(MARGEM_PAINEL, MARGEM_PAINEL, MARGEM_PAINEL, MARGEM_PAINEL);
    conteudo->addWidget(titulo);
    conteudo->addWidget(resumoClasses);
    conteudo->addSpacing(ESPACO);
    conteudo->addLayout(tabelas);
    conteudo->addWidget(botaoVoltar, 0, Qt::AlignHCenter);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(MARGEM_EXTERNA, MARGEM_EXTERNA, MARGEM_EXTERNA, MARGEM_EXTERNA);
    layout->addWidget(painel);

    connect(botaoVoltar, &QPushButton::clicked, this, &TelaHistorico::voltarPedido);
}

// ------------------- ATUALIZACAO --- //

void TelaHistorico::atualizar()
{
    preencherPartidas();
    preencherHerois();
    preencherResumoClasses();
}

void TelaHistorico::preencherPartidas()
{
    int quantidade = historico.quantidade();
    tabelaPartidas->setRowCount(quantidade);
    for (int i = 0; i < quantidade; i++) {
        const RegistroPartida& registro = historico.registroEm(quantidade - 1 - i);
        bool venceu = registro.getResultado() == ResultadoPartida::Vitoria;
        tabelaPartidas->setItem(i, COLUNA_DATA, novaCelula(QString::fromStdString(registro.getData())));
        tabelaPartidas->setItem(i, COLUNA_SEU_HEROI,
                                novaCelula(QString::fromStdString(registro.getHeroiJogador())));
        tabelaPartidas->setItem(i, COLUNA_CLASSE, novaCelula(nomeDaClasse(registro.getClasseJogador())));
        tabelaPartidas->setItem(i, COLUNA_HEROI_IA, novaCelula(QString::fromStdString(registro.getHeroiIA())));
        tabelaPartidas->setItem(i, COLUNA_RESULTADO, novaCelula(venceu ? "Vitória" : "Derrota"));
        tabelaPartidas->setItem(i, COLUNA_TURNOS, novaCelula(QString::number(registro.getTurnos())));
    }
}

/* Todos os personagens do catalogo aparecem, mesmo os que ainda nao jogaram */
void TelaHistorico::preencherHerois()
{
    int quantidade = catalogo.quantidadeHerois();
    tabelaHerois->setRowCount(quantidade);
    for (int i = 0; i < quantidade; i++) {
        const Heroi& heroi = catalogo.heroiEm(i);
        tabelaHerois->setItem(i, COLUNA_PERSONAGEM, novaCelula(QString::fromStdString(heroi.getPersonagem())));
        tabelaHerois->setItem(i, COLUNA_CLASSE_HEROI, novaCelula(nomeDaClasse(heroi.getClasse())));
        tabelaHerois->setItem(i, COLUNA_VITORIAS,
                              novaCelula(QString::number(historico.vitorias(heroi.getPersonagem()))));
        tabelaHerois->setItem(i, COLUNA_DERROTAS,
                              novaCelula(QString::number(historico.derrotas(heroi.getPersonagem()))));
    }
}

void TelaHistorico::preencherResumoClasses()
{
    std::vector<ClasseHeroi> classes;
    classes.push_back(ClasseHeroi::Deus);
    classes.push_back(ClasseHeroi::Semideus);
    classes.push_back(ClasseHeroi::Tita);

    QString resumo = QString::number(historico.quantidade()) + " partidas";
    for (int i = 0; i < static_cast<int>(classes.size()); i++) {
        resumo += "   |   " + nomeDaClasse(classes[i]) + ": " + QString::number(historico.vitorias(classes[i]))
                + " V / " + QString::number(historico.derrotas(classes[i])) + " D";
    }
    resumoClasses->setText(resumo);
}

// ------------------- FUNDO --- //

QString TelaHistorico::caminhoDoFundo() const
{
    return CAMINHO_FUNDO_OLIMPO;
}

int TelaHistorico::opacidadeDoVeu() const
{
    return VEU_OLIMPO;
}
