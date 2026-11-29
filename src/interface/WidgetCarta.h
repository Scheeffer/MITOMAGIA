#ifndef WIDGETCARTA_H
#define WIDGETCARTA_H

#include <QFrame>
#include <QPixmap>
#include <QRectF>
#include <QString>

class Carta;
class QMouseEvent;
class QPaintEvent;
class QPainter;

// ------------------- DESTAQUE DA CARTA --- //
// Borda que a tela pede ao widget: jogada disponivel, carta selecionada ou
// alvo valido da acao em andamento.

enum class DestaqueCarta { Nenhum, Disponivel, Selecionada, AlvoValido };

// ------------------- WIDGET CARTA --- //
// Desenha uma carta: custo, nome, arte, tipo, texto e ataque/vida.
// So LE a carta (const Carta*): quem decide o que acontece no clique e a tela.
// Sem carta (nullptr), desenha o verso, usado na mao da IA (RN33).
// Enquanto a arte nao existir em recursos/arte/, desenha um placeholder com a
// cor da classe e o nome da carta.

class WidgetCarta : public QFrame
{
    Q_OBJECT

public:
    explicit WidgetCarta(const Carta* carta = nullptr, QWidget* parent = nullptr);

    /* Troca a carta mostrada (nullptr = verso) e redesenha */
    void setCarta(const Carta* novaCarta);
    const Carta* getCarta() const;

    void setDestaque(DestaqueCarta novoDestaque);

    /* Linha curta sobre a arte, ex.: "Protegida", "Recém-chegada" (vazia = nenhuma) */
    void setEstado(const QString& novoEstado);

signals:
    /* Clique com o botao esquerdo */
    void clicada();

protected:
    void paintEvent(QPaintEvent* evento) override;

    /* Botao esquerdo emite clicada(); os outros seguem para a tela (cancelar) */
    void mousePressEvent(QMouseEvent* evento) override;

private:
    const Carta* carta;
    QPixmap arte;
    DestaqueCarta destaque;
    QString estado;

    // ------------------- DESENHO --- //

    void desenharVerso(QPainter& pintor, const QRectF& area);
    void desenharFrente(QPainter& pintor, const QRectF& area);
    void desenharTopo(QPainter& pintor, const QRectF& faixa);
    void desenharArte(QPainter& pintor, const QRectF& faixa);
    void desenharTexto(QPainter& pintor, const QRectF& faixaTipo, const QRectF& faixaTexto);
    void desenharAtributos(QPainter& pintor, const QRectF& faixa);

    /* Circulo com um numero (custo, ataque, vida) */
    void desenharNumero(QPainter& pintor, const QRectF& circulo, const QColor& cor, int numero);

    /* Cor da borda conforme o destaque */
    QColor corDaBorda() const;

    /* Carrega a arte do .qrc; fica nula (placeholder) se o arquivo nao existir */
    void carregarArte();

    /* Texto completo da carta na dica (tooltip), para ler cartas pequenas */
    void atualizarDica();
};

#endif // WIDGETCARTA_H
