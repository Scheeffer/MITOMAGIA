#ifndef ESTILO_H
#define ESTILO_H

#include "modelo/Enumeracoes.h"

#include <QColor>
#include <QFont>
#include <QPixmap>
#include <QString>

#include <string>

class QFrame;

// ------------------- ESTILO DA INTERFACE --- //
// Cores, fontes, nomes de exibicao e caminhos de arte usados por varias telas.
// Sao funcoes livres, como as de Campos.h: nao guardam estado, entao nao
// precisam de uma classe.

// ------------------- FONTES --- //
// Combinacao "Olimpo classico", embutida em recursos/fontes/ e registrada pelo
// main.cpp. Os nomes sao os que QFontDatabase::applicationFontFamilies devolve.
// Se um arquivo faltar, o Qt usa a fonte do sistema no lugar.

const char* const FAMILIA_TITULOS = "Cinzel";        // Cinzel Regular e Bold
const char* const FAMILIA_DESTAQUE = "Cinzel Black"; // nomes de carta e numeros
const char* const FAMILIA_TEXTO = "Nunito";          // Nunito Regular e Bold

/* Papel do texto na tela; cada papel tem familia e peso proprios */
enum class PapelDaFonte { Titulo, Subtitulo, Destaque, Texto, TextoNegrito };

/* Fonte do papel com o tamanho em pixels, para quem desenha com QPainter (WidgetCarta) */
QFont fonteDoPapel(PapelDaFonte papel, int pixels);

/* A mesma fonte como trecho de folha de estilo ("font-family: ...; font-weight: ...; font-size: ...px;") */
QString estiloDaFonte(PapelDaFonte papel, int pixels);

// ------------------- FUNDOS E PAINEIS --- //

const char* const CAMINHO_FUNDO_OLIMPO = ":/arte/fundos/olimpo.jpg";
const char* const CAMINHO_FUNDO_MESA = ":/arte/fundos/mesa.jpg";

/* Veu escuro sobre o Olimpo, de 0 (nenhum) a 255 (preto); a mesa fica sem veu */
const int VEU_OLIMPO = 60;

/* Painel escuro semitransparente, de cantos arredondados, para texto e botoes sobre o fundo */
QFrame* novoPainel();

// ------------------- CORES E NOMES (SOBRECARGA) --- //

/* Cor de cada classe de carta e de heroi */
QColor corDaClasse(ClasseCarta classe);
QColor corDaClasse(ClasseHeroi classe);

/* Nome com acento para a tela (os .txt usam os nomes sem acento) */
QString nomeDaClasse(ClasseCarta classe);
QString nomeDaClasse(ClasseHeroi classe);

/* Estilo de jogo da classe (secao 6 do documento de projeto), para a selecao de heroi e as regras */
QString identidadeDaClasse(ClasseHeroi classe);

/* Cor do balao de cada evento de batalha (TelaPartida) e da legenda (TelaRegras) */
QColor corDoEvento(TipoEventoBatalha tipo);

// ------------------- ARTE (RECURSOS DO QT) --- //

/* Caminho no .qrc da arte de uma carta (ex.: "cartas/N1.png" -> ":/arte/cartas/N1.png") */
QString caminhoArteCarta(const std::string& caminhoArte);

/* Caminho no .qrc da arte de um personagem (":/arte/herois/<personagem>.png") */
QString caminhoArteHeroi(const std::string& personagem);

/* Retrato do heroi com a moldura dourada dupla, com 'lado' pixels; nulo se a arte nao existir */
QPixmap retratoComMoldura(const QString& caminho, int lado);

// ------------------- FOLHAS DE ESTILO --- //

/* Estilo da janela inteira: textos, botoes, paineis, abas e tabelas */
QString folhaDeEstilo();

/* Botao de heroi: cor da classe; a borda acende quando o heroi e um alvo valido */
QString estiloDoHeroi(ClasseHeroi classe, bool destacado, PapelDaFonte fonte = PapelDaFonte::TextoNegrito);

#endif // ESTILO_H
