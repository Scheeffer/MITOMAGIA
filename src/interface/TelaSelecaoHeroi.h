#ifndef TELASELECAOHEROI_H
#define TELASELECAOHEROI_H

#include "TelaComFundo.h"

#include "modelo/Enumeracoes.h"

#include <QString>

class Catalogo;
class Heroi;
class QButtonGroup;
class QPushButton;

// ------------------- TELA SELECAO DE HEROI --- //
// Os 9 personagens do catalogo (RF02), em colunas por classe, com vida,
// escudo e poder. A IA recebe um personagem aleatorio na Partida (RN01).

class TelaSelecaoHeroi : public TelaComFundo
{
    Q_OBJECT

public:
    /* O catalogo ja deve estar carregado: os botoes sao montados aqui */
    explicit TelaSelecaoHeroi(const Catalogo& catalogo, QWidget* parent = nullptr);

signals:
    void heroiEscolhido(const QString& personagem);
    void voltarPedido();

protected:
    /* Vista do Monte Olimpo, com o veu leve dos menus */
    QString caminhoDoFundo() const override;
    int opacidadeDoVeu() const override;

private slots:
    /* O QButtonGroup entrega o indice do heroi no catalogo */
    void heroiClicado(int indice);

private:
    const Catalogo& catalogo;
    QButtonGroup* grupoHerois;

    /* Botao com nome, vida, escudo e poder; retrato com moldura se a arte existir no .qrc */
    QPushButton* criarBotaoHeroi(const Heroi& heroi);

    /* Coluna da grade em que a classe aparece */
    int colunaDaClasse(ClasseHeroi classe) const;
};

#endif // TELASELECAOHEROI_H
