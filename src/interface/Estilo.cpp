#include "Estilo.h"

#include <QFrame>
#include <QGuiApplication>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPointF>
#include <QRectF>
#include <QSize>
#include <QtMath>

// ------------------- CONSTANTES --- //

const char* const COR_NEUTRA = "#7d8597";
const char* const COR_DEUS = "#c99a2e";
const char* const COR_SEMIDEUS = "#3f7fd0";
const char* const COR_TITA = "#b06a3b";

// Baloes de batalha: legiveis sobre a pilula escura e diferentes das cores das classes
const char* const COR_EVENTO_DANO_VIDA = "#ff5a5a";
const char* const COR_EVENTO_DANO_ESCUDO = "#6fd0ff";
const char* const COR_EVENTO_CURA = "#5ee07a";
const char* const COR_EVENTO_BONUS = "#c69cff";
const char* const COR_EVENTO_PROTECAO = "#ffd166";

const char* const COR_BORDA_HEROI = "#11151f";
const char* const COR_BORDA_ALVO = "#ff5a36";
const int ESPESSURA_BORDA_HEROI = 2;
const int ESPESSURA_BORDA_ALVO = 4;
const int ESCURECER_FUNDO_HEROI = 130;
const int TAMANHO_TEXTO_HEROI = 13;

const char* const PREFIXO_ARTE = ":/arte/";
const char* const PASTA_ARTE_HEROIS = "herois/";
const char* const EXTENSAO_ARTE = ".png";

const int TAMANHO_TEXTO_ABA = 13;

// Painel escuro: cor, opacidade (0 = invisivel, 255 = opaco), canto e o fio dourado da borda
const char* const COR_PAINEL = "#121622";
const int OPACIDADE_PAINEL = 215;
const char* const COR_BORDA_PAINEL = "#c9a13b";
const int OPACIDADE_BORDA_PAINEL = 110;
const int RAIO_PAINEL = 12;
const char* const NOME_PAINEL = "painel";

// Moldura dourada dupla dos retratos: por fora uma linha escura, por dentro o fio dourado
const char* const COR_MOLDURA_ESCURA = "#11151f";
const char* const COR_MOLDURA_DOURADA = "#e0b84f";
const double ESPESSURA_MOLDURA_ESCURA = 2.0;
const double PROPORCAO_FIO_DOURADO = 0.025; // 48 px -> 1,2 px; 72 px -> 1,8 px
const double PROPORCAO_RAIO_RETRATO = 0.12;

// ------------------- FONTES --- //

/* Familia de cada papel (as constantes FAMILIA_* do Estilo.h) */
QString familiaDoPapel(PapelDaFonte papel)
{
    switch (papel) {
    case PapelDaFonte::Titulo:       return FAMILIA_TITULOS;
    case PapelDaFonte::Subtitulo:    return FAMILIA_TITULOS;
    case PapelDaFonte::Destaque:     return FAMILIA_DESTAQUE;
    case PapelDaFonte::Texto:        return FAMILIA_TEXTO;
    case PapelDaFonte::TextoNegrito: return FAMILIA_TEXTO;
    }
    return FAMILIA_TEXTO;
}

/* Peso de cada papel: Cinzel Bold, Cinzel Regular, Cinzel Black, Nunito Regular e Nunito Bold */
QFont::Weight pesoDoPapel(PapelDaFonte papel)
{
    switch (papel) {
    case PapelDaFonte::Titulo:       return QFont::Bold;
    case PapelDaFonte::Subtitulo:    return QFont::Normal;
    case PapelDaFonte::Destaque:     return QFont::Black;
    case PapelDaFonte::Texto:        return QFont::Normal;
    case PapelDaFonte::TextoNegrito: return QFont::Bold;
    }
    return QFont::Normal;
}

QFont fonteDoPapel(PapelDaFonte papel, int pixels)
{
    QFont fonte(familiaDoPapel(papel));
    fonte.setPixelSize(pixels);
    fonte.setWeight(pesoDoPapel(papel));
    return fonte;
}

QString estiloDaFonte(PapelDaFonte papel, int pixels)
{
    return "font-family: '" + familiaDoPapel(papel) + "'; font-weight: "
           + QString::number(static_cast<int>(pesoDoPapel(papel))) + "; font-size: " + QString::number(pixels)
           + "px;";
}

// ------------------- FUNDOS E PAINEIS --- //

/* Cor com transparencia no formato da folha de estilo: "rgba(r, g, b, a)" */
QString corComOpacidade(const char* cor, int opacidade)
{
    QColor base(cor);
    return QString("rgba(%1, %2, %3, %4)").arg(base.red()).arg(base.green()).arg(base.blue()).arg(opacidade);
}

/* A aparencia vem da regra QFrame#painel da folha de estilo, pelo nome do objeto */
QFrame* novoPainel()
{
    QFrame* painel = new QFrame;
    painel->setObjectName(NOME_PAINEL);
    return painel;
}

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

QColor corDoEvento(TipoEventoBatalha tipo)
{
    switch (tipo) {
    case TipoEventoBatalha::DanoVida:        return QColor(COR_EVENTO_DANO_VIDA);
    case TipoEventoBatalha::DanoEscudo:      return QColor(COR_EVENTO_DANO_ESCUDO);
    case TipoEventoBatalha::Cura:            return QColor(COR_EVENTO_CURA);
    case TipoEventoBatalha::Bonus:           return QColor(COR_EVENTO_BONUS);
    case TipoEventoBatalha::ProtecaoPerdida: return QColor(COR_EVENTO_PROTECAO);
    }
    return QColor(COR_EVENTO_DANO_VIDA);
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

/* A moldura e desenhada no proprio QPixmap: a borda da folha de estilo pega o
   botao inteiro, nao a imagem. O pixmap tem os pixels reais da tela (a maior
   escala entre os monitores, devicePixelRatio), e o QPainter trabalha em
   pixels logicos; assim a moldura fica nitida tambem com escala de 150%. */
QPixmap retratoComMoldura(const QString& caminho, int lado)
{
    QPixmap arte(caminho);
    if (arte.isNull()) {
        return QPixmap();
    }
    qreal escala = qGuiApp->devicePixelRatio();
    int ladoReal = qCeil(lado * escala);

    QPixmap retrato(ladoReal, ladoReal);
    retrato.fill(Qt::transparent);
    retrato.setDevicePixelRatio(escala);

    QPainter pintor(&retrato);
    pintor.setRenderHint(QPainter::Antialiasing);
    pintor.setRenderHint(QPainter::SmoothPixmapTransform);
    QRectF area(0, 0, lado, lado);
    double raio = lado * PROPORCAO_RAIO_RETRATO;
    double meiaEscura = ESPESSURA_MOLDURA_ESCURA / 2;

    // Arte reduzida com qualidade, recortada nos cantos arredondados
    QPixmap reduzida = arte.scaled(QSize(ladoReal, ladoReal), Qt::KeepAspectRatioByExpanding,
                                   Qt::SmoothTransformation);
    reduzida.setDevicePixelRatio(escala);
    QPainterPath recorte;
    recorte.addRoundedRect(area.adjusted(meiaEscura, meiaEscura, -meiaEscura, -meiaEscura), raio, raio);
    pintor.setClipPath(recorte);
    double sobraX = (ladoReal - reduzida.width()) / (2 * escala);
    double sobraY = (ladoReal - reduzida.height()) / (2 * escala);
    pintor.drawPixmap(QPointF(sobraX, sobraY), reduzida);
    pintor.setClipping(false);

    // Linha escura por fora e fio dourado logo por dentro
    pintor.setBrush(Qt::NoBrush);
    pintor.setPen(QPen(QColor(COR_MOLDURA_ESCURA), ESPESSURA_MOLDURA_ESCURA));
    pintor.drawRoundedRect(area.adjusted(meiaEscura, meiaEscura, -meiaEscura, -meiaEscura), raio, raio);
    double fio = lado * PROPORCAO_FIO_DOURADO;
    double recuo = ESPESSURA_MOLDURA_ESCURA + fio / 2;
    pintor.setPen(QPen(QColor(COR_MOLDURA_DOURADA), fio));
    pintor.drawRoundedRect(area.adjusted(recuo, recuo, -recuo, -recuo), raio - recuo, raio - recuo);
    return retrato;
}

// ------------------- FOLHAS DE ESTILO --- //

/* Sem fonte nas regras de texto comum: vale a do programa (Nunito, QApplication::setFont no main.cpp) */
QString folhaDeEstilo()
{
    QString corPainel = corComOpacidade(COR_PAINEL, OPACIDADE_PAINEL);
    QString bordaPainel = corComOpacidade(COR_BORDA_PAINEL, OPACIDADE_BORDA_PAINEL);
    return "QMainWindow, QDialog { background-color: #1d2333; }"
           "QLabel { color: #f3ead7; }"
           "QFrame#" + QString(NOME_PAINEL) + " { background-color: " + corPainel + "; border: 1px solid "
           + bordaPainel + "; border-radius: " + QString::number(RAIO_PAINEL) + "px; }"
           "QPushButton { background-color: #c9a13b; color: #1d2333; border: 2px solid #8a6d1f;"
           "  border-radius: 6px; padding: 6px 14px; font-weight: bold; }"
           "QPushButton:hover { background-color: #ddb653; }"
           "QPushButton:disabled { background-color: #4a4c55; color: #9a978d; border-color: #3a3c44; }"
           "QListWidget, QTableWidget { background-color: #262d40; color: #f3ead7;"
           "  border: 1px solid #3c4560; gridline-color: #3c4560; }"
           "QHeaderView::section { background-color: #333c55; color: #f3ead7; border: none; padding: 4px;"
           "  font-weight: bold; }"
           "QTableCornerButton::section { background-color: #333c55; border: none; }"
           "QTabWidget::pane { border: 1px solid #3c4560; background-color: #262d40; }"
           "QTabBar::tab { background: #333c55; color: #f3ead7; padding: 6px 16px; "
           + estiloDaFonte(PapelDaFonte::Titulo, TAMANHO_TEXTO_ABA) + " }"
           "QTabBar::tab:selected { background: #c9a13b; color: #1d2333; }"
           "QSpinBox { background-color: #262d40; color: #f3ead7; border: 1px solid #3c4560; padding: 3px; }"
           "QToolTip { background-color: #f3ead7; color: #1d2333; border: 1px solid #8a6d1f; }";
}

QString estiloDoHeroi(ClasseHeroi classe, bool destacado, PapelDaFonte fonte)
{
    QColor fundo = corDaClasse(classe).darker(ESCURECER_FUNDO_HEROI);
    QString borda = destacado ? COR_BORDA_ALVO : COR_BORDA_HEROI;
    int espessura = destacado ? ESPESSURA_BORDA_ALVO : ESPESSURA_BORDA_HEROI;
    QString regra = "background-color: " + fundo.name() + "; color: #fdf8ec; border: "
                  + QString::number(espessura) + "px solid " + borda
                  + "; border-radius: 8px; padding: 4px 12px; text-align: left; "
                  + estiloDaFonte(fonte, TAMANHO_TEXTO_HEROI);
    return "QPushButton { " + regra + " } QPushButton:hover { " + regra + " }";
}
