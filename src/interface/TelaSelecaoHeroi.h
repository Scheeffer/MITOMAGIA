#ifndef TELASELECAOHEROI_H
#define TELASELECAOHEROI_H

#include "modelo/Enumeracoes.h"

#include <QString>
#include <QWidget>

class Catalogo;
class Heroi;
class QButtonGroup;
class QPushButton;

// ------------------- TELA SELECAO DE HEROI --- //
// Os 9 personagens do catalogo (RF02), em colunas por classe, com vida,
// escudo e poder. A IA recebe um personagem aleatorio na Partida (RN01).

class TelaSelecaoHeroi : public QWidget
{
    Q_OBJECT

public:
    /* O catalogo ja deve estar carregado: os botoes sao montados aqui */
    explicit TelaSelecaoHeroi(const Catalogo& catalogo, QWidget* parent = nullptr);

signals:
    void heroiEscolhido(const QString& personagem);
    void voltarPedido();

private slots:
    /* O QButtonGroup entrega o indice do heroi no catalogo */
    void heroiClicado(int indice);

private:
    const Catalogo& catalogo;
    QButtonGroup* grupoHerois;

    /* Botao com nome, vida, escudo e poder; arte do .qrc se existir */
    QPushButton* criarBotaoHeroi(const Heroi& heroi);

    /* Coluna da grade em que a classe aparece */
    int colunaDaClasse(ClasseHeroi classe) const;
};

#endif // TELASELECAOHEROI_H
