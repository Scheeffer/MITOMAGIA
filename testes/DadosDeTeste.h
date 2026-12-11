#ifndef DADOSDETESTE_H
#define DADOSDETESTE_H

#include <string>

class Carta;
class Catalogo;
class Criatura;
class Jogador;

// ------------------- DADOS DE TESTE --- //
// Cartas e herois criados direto no codigo, sem ler arquivos: os testes das
// regras nao dependem da persistencia. TestesPersistencia os compara com os .txt.
// Os valores sao os da secao 6 (cartas) e 5.3 (herois) do documento de projeto.

/* Preenche o catalogo com as 40 cartas e os 9 personagens */
void preencherCatalogo(Catalogo& catalogo);

/* Copia (new) de um modelo do catalogo pelo id; nullptr se nao existir */
Carta* copiaDoCatalogo(const Catalogo& catalogo, const std::string& id);

/* Criatura simples para testes (custo 1, neutra, sem efeitos) */
Criatura* novaCriatura(const std::string& nome, int ataque, int vida, bool provocar = false,
                       bool investida = false, bool protecao = false);

/* Entrega a carta ao jogador (que vira o dono) e a coloca na mao */
Carta* colocarNaMao(Jogador& jogador, Carta* carta);

/* Entrega a criatura ao jogador e a coloca direto na mesa; pronta = ja pode atacar */
Criatura* colocarNaMesa(Jogador& jogador, Criatura* criatura, bool pronta);

#endif // DADOSDETESTE_H
