#ifndef ESTILO_H
#define ESTILO_H

#include "modelo/Enumeracoes.h"

#include <QColor>
#include <QString>

#include <string>

// ------------------- ESTILO DA INTERFACE --- //
// Cores, nomes de exibicao e caminhos de arte usados por varias telas.
// Sao funcoes livres, como as de Campos.h: nao guardam estado, entao nao
// precisam de uma classe.

// ------------------- CORES E NOMES (SOBRECARGA) --- //

/* Cor de cada classe de carta e de heroi */
QColor corDaClasse(ClasseCarta classe);
QColor corDaClasse(ClasseHeroi classe);

/* Nome com acento para a tela (os .txt usam os nomes sem acento) */
QString nomeDaClasse(ClasseCarta classe);
QString nomeDaClasse(ClasseHeroi classe);

/* Estilo de jogo da classe (secao 6 do documento de projeto), para a selecao de heroi e as regras */
QString identidadeDaClasse(ClasseHeroi classe);

// ------------------- ARTE (RECURSOS DO QT) --- //

/* Caminho no .qrc da arte de uma carta (ex.: "cartas/N1.png" -> ":/arte/cartas/N1.png") */
QString caminhoArteCarta(const std::string& caminhoArte);

/* Caminho no .qrc da arte de um personagem (":/arte/herois/<personagem>.png") */
QString caminhoArteHeroi(const std::string& personagem);

// ------------------- FOLHAS DE ESTILO --- //

/* Estilo da janela inteira: fundo, textos, botoes, abas e tabelas */
QString folhaDeEstilo();

/* Botao de heroi: cor da classe; a borda acende quando o heroi e um alvo valido */
QString estiloDoHeroi(ClasseHeroi classe, bool destacado);

#endif // ESTILO_H
