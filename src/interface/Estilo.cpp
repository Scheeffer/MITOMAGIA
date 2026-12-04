#include "Estilo.h"

// ------------------- CONSTANTES --- //

const char* const COR_NEUTRA = "#7d8597";
const char* const COR_DEUS = "#c99a2e";
const char* const COR_SEMIDEUS = "#3f7fd0";
const char* const COR_TITA = "#b06a3b";

const char* const COR_BORDA_HEROI = "#11151f";
const char* const COR_BORDA_ALVO = "#ff5a36";
const int ESPESSURA_BORDA_HEROI = 2;
const int ESPESSURA_BORDA_ALVO = 4;
const int ESCURECER_FUNDO_HEROI = 130;

const char* const PREFIXO_ARTE = ":/arte/";
const char* const PASTA_ARTE_HEROIS = "herois/";
const char* const EXTENSAO_ARTE = ".png";

// ------------------- CORES E NOMES (SOBRECARGA) --- //

QColor corDaClasse(ClasseCarta classe)
{
    switch (classe) {
    case ClasseCarta::Neutra:   return QColor(COR_NEUTRA);
    case ClasseCarta::Deus:     return QColor(COR_DEUS);
    case ClasseCarta::Semideus: return QColor(COR_SEMIDEUS);
    case ClasseCarta::Tita:     return QColor(COR_TITA);
    }
    return QColor(COR_NEUTRA);
}

QColor corDaClasse(ClasseHeroi classe)
{
    switch (classe) {
    case ClasseHeroi::Deus:     return QColor(COR_DEUS);
    case ClasseHeroi::Semideus: return QColor(COR_SEMIDEUS);
    case ClasseHeroi::Tita:     return QColor(COR_TITA);
    }
    return QColor(COR_NEUTRA);
}

QString nomeDaClasse(ClasseCarta classe)
{
    switch (classe) {
    case ClasseCarta::Neutra:   return "Neutra";
    case ClasseCarta::Deus:     return "Deus";
    case ClasseCarta::Semideus: return "Semideus";
    case ClasseCarta::Tita:     return "Titã";
    }
    return "";
}

QString nomeDaClasse(ClasseHeroi classe)
{
    switch (classe) {
    case ClasseHeroi::Deus:     return "Deus";
    case ClasseHeroi::Semideus: return "Semideus";
    case ClasseHeroi::Tita:     return "Titã";
    }
    return "";
}

QString identidadeDaClasse(ClasseHeroi classe)
{
    switch (classe) {
    case ClasseHeroi::Deus:     return "Dano direto e cura; cartas caras e fortes";
    case ClasseHeroi::Semideus: return "Ataques rápidos e buffs baratos";
    case ClasseHeroi::Tita:     return "Defesa e controle da renda do adversário";
    }
    return "";
}

// ------------------- ARTE (RECURSOS DO QT) --- //

QString caminhoArteCarta(const std::string& caminhoArte)
{
    return QString(PREFIXO_ARTE) + QString::fromStdString(caminhoArte);
}

QString caminhoArteHeroi(const std::string& personagem)
{
    return QString(PREFIXO_ARTE) + PASTA_ARTE_HEROIS + QString::fromStdString(personagem) + EXTENSAO_ARTE;
}

// ------------------- FOLHAS DE ESTILO --- //

QString folhaDeEstilo()
{
    return "QMainWindow, QDialog { background-color: #1d2333; }"
           "QLabel { color: #f3ead7; }"
           "QPushButton { background-color: #c9a13b; color: #1d2333; border: 2px solid #8a6d1f;"
           "  border-radius: 6px; padding: 6px 14px; font-weight: bold; }"
           "QPushButton:hover { background-color: #ddb653; }"
           "QPushButton:disabled { background-color: #4a4c55; color: #9a978d; border-color: #3a3c44; }"
           "QListWidget, QTableWidget { background-color: #262d40; color: #f3ead7;"
           "  border: 1px solid #3c4560; gridline-color: #3c4560; }"
           "QHeaderView::section { background-color: #333c55; color: #f3ead7; border: none; padding: 4px; }"
           "QTableCornerButton::section { background-color: #333c55; border: none; }"
           "QTabWidget::pane { border: 1px solid #3c4560; }"
           "QTabBar::tab { background: #333c55; color: #f3ead7; padding: 6px 16px; }"
           "QTabBar::tab:selected { background: #c9a13b; color: #1d2333; }"
           "QSpinBox { background-color: #262d40; color: #f3ead7; border: 1px solid #3c4560; padding: 3px; }"
           "QToolTip { background-color: #f3ead7; color: #1d2333; border: 1px solid #8a6d1f; }";
}

QString estiloDoHeroi(ClasseHeroi classe, bool destacado)
{
    QColor fundo = corDaClasse(classe).darker(ESCURECER_FUNDO_HEROI);
    QString borda = destacado ? COR_BORDA_ALVO : COR_BORDA_HEROI;
    int espessura = destacado ? ESPESSURA_BORDA_ALVO : ESPESSURA_BORDA_HEROI;
    QString regra = "background-color: " + fundo.name() + "; color: #fdf8ec; border: "
                  + QString::number(espessura) + "px solid " + borda
                  + "; border-radius: 8px; padding: 4px 12px; font-weight: bold; text-align: left;";
    return "QPushButton { " + regra + " } QPushButton:hover { " + regra + " }";
}
