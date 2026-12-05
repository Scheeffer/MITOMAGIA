#include "WidgetCarta.h"

#include "Estilo.h"

#include "modelo/Atributos.h"
#include "modelo/Carta.h"
#include "modelo/Tesouro.h"

#include <QFile>
#include <QFont>
#include <QFontMetrics>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>
#include <QRect>

// ------------------- CONSTANTES --- //
// Proporcoes do desenho em relacao ao tamanho do widget: a mesma carta serve
// para a mao, a mesa e o mulligan, cada uma com seu tamanho.

const double MARGEM_EXTERNA = 2.0;
const double RAIO_CANTO = 8.0;
const double PROPORCAO_MARGEM = 0.05;

const double FATIA_TOPO = 0.15;
const double FATIA_ARTE = 0.33;
const double FATIA_TIPO = 0.08;
const double FATIA_RODAPE = 0.15;
const double FATIA_FAIXA_ESTADO = 0.30;

const double PROPORCAO_FONTE_NOME = 0.105;
const double PROPORCAO_FONTE_TEXTO = 0.092;
const double PROPORCAO_FONTE_TIPO = 0.082;
const double PROPORCAO_FONTE_PLACEHOLDER = 0.12;
const double PROPORCAO_FONTE_NUMERO = 0.62;
const double PROPORCAO_FONTE_VERSO = 0.16;
const int FONTE_MINIMA = 8;
const int FONTE_MINIMA_NOME = 9;
const int ALTURA_SEM_LIMITE = 1000;

const int ESPESSURA_BORDA_NORMAL = 2;
const int ESPESSURA_BORDA_DESTAQUE = 4;
const int ESCURECER_MOLDURA = 160;
const int ALFA_FAIXA_ESTADO = 170;
const double DESLOCAMENTO_SOMBRA = 1.0;
const double ESPACO_APOS_CUSTO = 3.0;
const double RECUO_TEXTO_HORIZONTAL = 2.0;
const double RECUO_TEXTO_VERTICAL = 1.0;

const char* const COR_BORDA_NORMAL = "#11151f";
const char* const COR_BORDA_DISPONIVEL = "#3ddc84";
const char* const COR_BORDA_SELECIONADA = "#ffd400";
const char* const COR_BORDA_ALVO = "#ff5a36";
const char* const COR_VERSO = "#3b2a5c";
const char* const COR_DETALHE_VERSO = "#c9a13b";
const char* const COR_CUSTO = "#2d6cdf";
const char* const COR_ATAQUE = "#d9971c";
const char* const COR_VIDA = "#c8312f";
const char* const COR_PERGAMINHO = "#f3ead7";
const char* const COR_TINTA = "#2a2116";
const char* const COR_LETRA_CLARA = "#fdf8ec";

const char* const TEXTO_VERSO = "MITO\nMAGIA";

// ------------------- AUXILIARES DO ARQUIVO --- //

/* Fonte do papel (Estilo.h) em pixels, proporcional a medida e nunca menor que a minima.
   O WidgetCarta desenha com QPainter: a fonte padrao do programa nao chega aqui sozinha */
QFont fonteProporcional(PapelDaFonte papel, double medida, double proporcao)
{
    int tamanho = static_cast<int>(medida * proporcao);
    return fonteDoPapel(papel, tamanho < FONTE_MINIMA ? FONTE_MINIMA : tamanho);
}

/* Maior tamanho, de 'inicial' ate 'minimo', em que o texto cabe inteiro na area,
   quebrando as linhas entre as palavras (no nome da carta, a faixa so tem altura
   para uma ou duas linhas). 0 = nao cabe nem no minimo */
int tamanhoQueCabe(PapelDaFonte papel, const QString& texto, const QRectF& area, int inicial, int minimo)
{
    QRect semLimite(0, 0, static_cast<int>(area.width()), ALTURA_SEM_LIMITE);
    for (int tamanho = inicial; tamanho >= minimo; tamanho--) {
        QFontMetrics medidas(fonteDoPapel(papel, tamanho));
        QRect necessario = medidas.boundingRect(semLimite, Qt::TextWordWrap, texto);
        if (necessario.width() <= area.width() && necessario.height() <= area.height()) {
            return tamanho;
        }
    }
    return 0;
}

// ------------------- CONSTRUTOR --- //

WidgetCarta::WidgetCarta(const Carta* carta, QWidget* parent)
    : QFrame(parent),
      carta(nullptr),
      arte(),
      destaque(DestaqueCarta::Nenhum),
      estado()
{
    setFrameShape(QFrame::NoFrame);
    setCursor(Qt::PointingHandCursor);
    setCarta(carta);
}

// ------------------- ESTADO --- //

void WidgetCarta::setCarta(const Carta* novaCarta)
{
    if (novaCarta != carta) {
        carta = novaCarta;
        carregarArte();
    }
    // Mesmo ponteiro: a criatura pode ter mudado (dano, buff), entao redesenha sempre
    atualizarDica();
    update();
}

const Carta* WidgetCarta::getCarta() const
{
    return carta;
}

void WidgetCarta::setDestaque(DestaqueCarta novoDestaque)
{
    if (novoDestaque != destaque) {
        destaque = novoDestaque;
        update();
    }
}

void WidgetCarta::setEstado(const QString& novoEstado)
{
    if (novoEstado != estado) {
        estado = novoEstado;
        update();
    }
}

// ------------------- EVENTOS --- //

void WidgetCarta::paintEvent(QPaintEvent* evento)
{
    Q_UNUSED(evento);
    QPainter pintor(this);
    pintor.setRenderHint(QPainter::Antialiasing);
    QRectF area = QRectF(rect()).adjusted(MARGEM_EXTERNA, MARGEM_EXTERNA, -MARGEM_EXTERNA, -MARGEM_EXTERNA);
    if (carta == nullptr) {
        desenharVerso(pintor, area);
    } else {
        desenharFrente(pintor, area);
    }
}

void WidgetCarta::mousePressEvent(QMouseEvent* evento)
{
    if (evento->button() == Qt::LeftButton) {
        evento->accept();
        emit clicada();
        return;
    }
    // Ignorado aqui: o clique direito chega a tela, que cancela a selecao
    QFrame::mousePressEvent(evento);
}

// ------------------- DESENHO --- //

void WidgetCarta::desenharVerso(QPainter& pintor, const QRectF& area)
{
    pintor.setPen(QPen(corDaBorda(), ESPESSURA_BORDA_NORMAL));
    pintor.setBrush(QColor(COR_VERSO));
    pintor.drawRoundedRect(area, RAIO_CANTO, RAIO_CANTO);

    double margem = area.width() * PROPORCAO_MARGEM * 2;
    QRectF interna = area.adjusted(margem, margem, -margem, -margem);
    pintor.setPen(QPen(QColor(COR_DETALHE_VERSO), ESPESSURA_BORDA_NORMAL));
    pintor.setBrush(Qt::NoBrush);
    pintor.drawRoundedRect(interna, RAIO_CANTO / 2, RAIO_CANTO / 2);
    // No verso pequeno (mao da IA) o texto nao cabe: fica so a moldura
    int inicial = fonteProporcional(PapelDaFonte::Destaque, area.width(), PROPORCAO_FONTE_VERSO).pixelSize();
    int tamanho = tamanhoQueCabe(PapelDaFonte::Destaque, TEXTO_VERSO, interna, inicial, FONTE_MINIMA);
    if (tamanho > 0) {
        pintor.setFont(fonteDoPapel(PapelDaFonte::Destaque, tamanho));
        pintor.drawText(interna, Qt::AlignCenter, TEXTO_VERSO);
    }
}

void WidgetCarta::desenharFrente(QPainter& pintor, const QRectF& area)
{
    int espessura = (destaque == DestaqueCarta::Nenhum) ? ESPESSURA_BORDA_NORMAL : ESPESSURA_BORDA_DESTAQUE;
    pintor.setPen(QPen(corDaBorda(), espessura));
    pintor.setBrush(corDaClasse(carta->getClasse()).darker(ESCURECER_MOLDURA));
    pintor.drawRoundedRect(area, RAIO_CANTO, RAIO_CANTO);

    double margem = area.width() * PROPORCAO_MARGEM;
    QRectF interna = area.adjusted(margem, margem, -margem, -margem);
    double altura = interna.height();
    bool temAtributos = carta->tipo() == TipoCarta::Criatura;
    double alturaRodape = temAtributos ? altura * FATIA_RODAPE : 0.0;

    // Faixas de cima para baixo: topo, arte, tipo, texto e (so criatura) ataque/vida
    double y = interna.top();
    QRectF faixaTopo(interna.left(), y, interna.width(), altura * FATIA_TOPO);
    y += faixaTopo.height();
    QRectF faixaArte(interna.left(), y, interna.width(), altura * FATIA_ARTE);
    y += faixaArte.height();
    QRectF faixaTipo(interna.left(), y, interna.width(), altura * FATIA_TIPO);
    y += faixaTipo.height();
    QRectF faixaTexto(interna.left(), y, interna.width(), interna.bottom() - y - alturaRodape);
    QRectF faixaRodape(interna.left(), interna.bottom() - alturaRodape, interna.width(), alturaRodape);

    desenharTopo(pintor, faixaTopo);
    desenharArte(pintor, faixaArte);
    desenharTexto(pintor, faixaTipo, faixaTexto);
    if (temAtributos) {
        desenharAtributos(pintor, faixaRodape);
    }
}

/* Custo no circulo azul e o nome ao lado. Nome longo: a fonte diminui ate um
   minimo legivel e, se preciso, o nome quebra em duas linhas; se nem assim
   couber, termina em "..." e o nome inteiro fica na dica (atualizarDica) */
void WidgetCarta::desenharTopo(QPainter& pintor, const QRectF& faixa)
{
    double diametro = faixa.height();
    QRectF circulo(faixa.left(), faixa.top(), diametro, diametro);
    desenharNumero(pintor, circulo, QColor(COR_CUSTO), carta->getCusto());

    QRectF areaNome = faixa.adjusted(diametro + ESPACO_APOS_CUSTO, 0, 0, 0);
    QString nome = QString::fromStdString(carta->getNome());
    int inicial = fonteProporcional(PapelDaFonte::Destaque, width(), PROPORCAO_FONTE_NOME).pixelSize();
    int tamanho = tamanhoQueCabe(PapelDaFonte::Destaque, nome, areaNome, inicial, FONTE_MINIMA_NOME);
    pintor.setPen(QColor(COR_LETRA_CLARA));
    if (tamanho > 0) {
        pintor.setFont(fonteDoPapel(PapelDaFonte::Destaque, tamanho));
        pintor.drawText(areaNome, Qt::AlignVCenter | Qt::AlignLeft | Qt::TextWordWrap, nome);
        return;
    }
    QFont minima = fonteDoPapel(PapelDaFonte::Destaque, FONTE_MINIMA_NOME);
    pintor.setFont(minima);
    nome = QFontMetrics(minima).elidedText(nome, Qt::ElideRight, static_cast<int>(areaNome.width()));
    pintor.drawText(areaNome, Qt::AlignVCenter | Qt::AlignLeft, nome);
}

/* Arte do .qrc ou, sem arte, placeholder: cor da classe com o nome da carta */
void WidgetCarta::desenharArte(QPainter& pintor, const QRectF& faixa)
{
    pintor.save();
    pintor.setClipRect(faixa);
    if (!arte.isNull()) {
        QPixmap ajustada = arte.scaled(faixa.size().toSize(), Qt::KeepAspectRatioByExpanding,
                                       Qt::SmoothTransformation);
        double x = faixa.left() + (faixa.width() - ajustada.width()) / 2;
        double y = faixa.top() + (faixa.height() - ajustada.height()) / 2;
        pintor.drawPixmap(QPointF(x, y), ajustada);
    } else {
        // Placeholder: o nome encolhe ate caber na faixa (no minimo, o que sobrar e cortado; o nome esta na dica)
        pintor.fillRect(faixa, corDaClasse(carta->getClasse()));
        QString nome = QString::fromStdString(carta->getNome());
        int inicial = fonteProporcional(PapelDaFonte::Titulo, width(), PROPORCAO_FONTE_PLACEHOLDER).pixelSize();
        int tamanho = tamanhoQueCabe(PapelDaFonte::Titulo, nome, faixa, inicial, FONTE_MINIMA);
        pintor.setFont(fonteDoPapel(PapelDaFonte::Titulo, tamanho > 0 ? tamanho : FONTE_MINIMA));
        int alinhamento = Qt::AlignCenter | Qt::TextWordWrap;
        pintor.setPen(QColor(COR_TINTA));
        pintor.drawText(faixa.translated(DESLOCAMENTO_SOMBRA, DESLOCAMENTO_SOMBRA), alinhamento, nome);
        pintor.setPen(QColor(COR_LETRA_CLARA));
        pintor.drawText(faixa, alinhamento, nome);
    }

    if (!estado.isEmpty()) {
        double alturaFaixa = faixa.height() * FATIA_FAIXA_ESTADO;
        QRectF faixaEstado(faixa.left(), faixa.bottom() - alturaFaixa, faixa.width(), alturaFaixa);
        pintor.fillRect(faixaEstado, QColor(0, 0, 0, ALFA_FAIXA_ESTADO));
        pintor.setFont(fonteProporcional(PapelDaFonte::TextoNegrito, width(), PROPORCAO_FONTE_TIPO));
        pintor.setPen(QColor(COR_LETRA_CLARA));
        pintor.drawText(faixaEstado, Qt::AlignCenter, estado);
    }
    pintor.restore();
}

/* Tipo e classe numa linha; texto (ou a frase, se nao houver texto) no pergaminho */
void WidgetCarta::desenharTexto(QPainter& pintor, const QRectF& faixaTipo, const QRectF& faixaTexto)
{
    QFont fonteTipo = fonteProporcional(PapelDaFonte::Texto, width(), PROPORCAO_FONTE_TIPO);
    fonteTipo.setItalic(true);
    pintor.setFont(fonteTipo);
    pintor.setPen(QColor(COR_LETRA_CLARA));
    QString tipo = QString::fromStdString(carta->descricaoTipo()) + " · " + nomeDaClasse(carta->getClasse());
    tipo = QFontMetrics(fonteTipo).elidedText(tipo, Qt::ElideRight, static_cast<int>(faixaTipo.width()));
    pintor.drawText(faixaTipo, Qt::AlignCenter, tipo);

    pintor.setPen(Qt::NoPen);
    pintor.setBrush(QColor(COR_PERGAMINHO));
    pintor.drawRoundedRect(faixaTexto, RAIO_CANTO / 2, RAIO_CANTO / 2);

    // Efeito longo em carta pequena: a fonte diminui ate o texto caber no pergaminho
    QString texto = QString::fromStdString(carta->texto());
    bool ehFrase = texto.isEmpty();
    if (ehFrase) {
        texto = QString::fromStdString(carta->getFrase());
    }
    QRectF areaTexto = faixaTexto.adjusted(RECUO_TEXTO_HORIZONTAL, RECUO_TEXTO_VERTICAL,
                                           -RECUO_TEXTO_HORIZONTAL, -RECUO_TEXTO_VERTICAL);
    int inicial = fonteProporcional(PapelDaFonte::Texto, width(), PROPORCAO_FONTE_TEXTO).pixelSize();
    int tamanho = tamanhoQueCabe(PapelDaFonte::Texto, texto, areaTexto, inicial, FONTE_MINIMA);
    QFont fonteTexto = fonteDoPapel(PapelDaFonte::Texto, tamanho > 0 ? tamanho : FONTE_MINIMA);
    fonteTexto.setItalic(ehFrase);
    pintor.setFont(fonteTexto);
    pintor.setPen(QColor(COR_TINTA));
    pintor.drawText(areaTexto, Qt::AlignCenter | Qt::TextWordWrap, texto);
}

/* Ataque a esquerda e vida a direita, valores atuais */
void WidgetCarta::desenharAtributos(QPainter& pintor, const QRectF& faixa)
{
    Atributos atributos = carta->getAtributos();
    double diametro = faixa.height();
    QRectF circuloAtaque(faixa.left(), faixa.top(), diametro, diametro);
    QRectF circuloVida(faixa.right() - diametro, faixa.top(), diametro, diametro);
    desenharNumero(pintor, circuloAtaque, QColor(COR_ATAQUE), atributos.getAtaque());
    desenharNumero(pintor, circuloVida, QColor(COR_VIDA), atributos.getVida());
}

void WidgetCarta::desenharNumero(QPainter& pintor, const QRectF& circulo, const QColor& cor, int numero)
{
    pintor.setPen(QPen(QColor(COR_BORDA_NORMAL), 1));
    pintor.setBrush(cor);
    pintor.drawEllipse(circulo);
    pintor.setFont(fonteProporcional(PapelDaFonte::Destaque, circulo.height(), PROPORCAO_FONTE_NUMERO));
    pintor.setPen(QColor(COR_LETRA_CLARA));
    pintor.drawText(circulo, Qt::AlignCenter, QString::number(numero));
}

// ------------------- AUXILIARES --- //

QColor WidgetCarta::corDaBorda() const
{
    switch (destaque) {
    case DestaqueCarta::Nenhum:      return QColor(COR_BORDA_NORMAL);
    case DestaqueCarta::Disponivel:  return QColor(COR_BORDA_DISPONIVEL);
    case DestaqueCarta::Selecionada: return QColor(COR_BORDA_SELECIONADA);
    case DestaqueCarta::AlvoValido:  return QColor(COR_BORDA_ALVO);
    }
    return QColor(COR_BORDA_NORMAL);
}

void WidgetCarta::carregarArte()
{
    arte = QPixmap();
    if (carta == nullptr) {
        return;
    }
    QString caminho = caminhoArteCarta(carta->getCaminhoArte());
    if (QFile::exists(caminho)) {
        arte.load(caminho);
    }
}

void WidgetCarta::atualizarDica()
{
    if (carta == nullptr) {
        setToolTip("");
        return;
    }
    QString dica = "<b>" + QString::fromStdString(carta->getNome()).toHtmlEscaped() + "</b> — "
                 + QString::fromStdString(textoDracmas(carta->getCusto())) + "<br><i>"
                 + QString::fromStdString(carta->descricaoTipo()) + " · " + nomeDaClasse(carta->getClasse())
                 + "</i>";
    if (carta->tipo() == TipoCarta::Criatura) {
        Atributos atributos = carta->getAtributos();
        dica += "<br>Ataque " + QString::number(atributos.getAtaque()) + " · Vida "
              + QString::number(atributos.getVida());
    }
    if (!carta->texto().empty()) {
        dica += "<br>" + QString::fromStdString(carta->texto()).toHtmlEscaped();
    }
    if (!carta->getFrase().empty()) {
        dica += "<br><i>\"" + QString::fromStdString(carta->getFrase()).toHtmlEscaped() + "\"</i>";
    }
    setToolTip(dica);
}
