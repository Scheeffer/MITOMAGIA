#include "Testes.h"

#include "DadosDeTeste.h"

#include "modelo/Atributos.h"
#include "modelo/Criatura.h"
#include "modelo/Heroi.h"
#include "persistencia/Catalogo.h"

#include <sstream>

// ------------------- TESTES DE ATRIBUTOS E CARTAS --- //

void testarCartas(Verificador& verificador)
{
    verificador.secao("Atributos e cartas");

    // Operadores de Atributos
    Atributos soma = Atributos(1, 2) + Atributos(2, 3);
    verificador.verificar(soma == Atributos(3, 5), "Atributos(1,2) + Atributos(2,3) == Atributos(3,5)");
    verificador.verificar(!(Atributos(1, 1) == Atributos(1, 2)), "Atributos diferentes nao sao ==");

    // Carta == Carta e clonar()
    Catalogo catalogo;
    preencherCatalogo(catalogo);
    Carta* hoplita = copiaDoCatalogo(catalogo, "N1");
    Carta* outroHoplita = copiaDoCatalogo(catalogo, "N1");
    Carta* centauro = copiaDoCatalogo(catalogo, "N3");
    verificador.verificar(*hoplita == *outroHoplita, "copias do mesmo modelo sao == (mesmo id)");
    verificador.verificar(!(*hoplita == *centauro), "cartas de ids diferentes nao sao ==");
    verificador.verificar(hoplita != outroHoplita, "clonar() cria um objeto novo");
    verificador.verificar(hoplita->tipo() == TipoCarta::Criatura && centauro->tipo() == TipoCarta::Criatura,
                          "clonar() preserva o tipo concreto (copia polimorfica)");

    Criatura original("N1", "Hoplita Estagiário", 1, ClasseCarta::Neutra, "", CategoriaCriatura::Lacaio,
                      Atributos(1, 2), true, false, false);
    Carta* clone = original.clonar();
    verificador.verificar(clone->texto() == "Provocar" && clone->getNome() == original.getNome()
                              && *clone == original,
                          "clonar() copia nome, id e palavras-chave");
    delete clone;
    delete hoplita;
    delete outroHoplita;
    delete centauro;

    // Protecao
    Criatura pegaso("S3", "Pégaso sem Freio", 3, ClasseCarta::Semideus, "", CategoriaCriatura::Monstro,
                    Atributos(3, 2), false, true, true);
    int anulado = pegaso.receberDano(5);
    verificador.verificar(pegaso.getVida() == 2 && !pegaso.estaProtegida(), "Protecao ignora o primeiro dano");
    verificador.verificar(anulado == 0, "dano anulado pela Protecao: receberDano() devolve 0");
    pegaso.receberDano(1);
    verificador.verificar(pegaso.getVida() == 1, "Protecao so vale para o primeiro dano");
    verificador.verificar(pegaso.receberDano(4) == 1, "criatura com 1 de vida que recebe 4: dano efetivo 1");

    // Dano mutuo
    Criatura atacante("A", "Atacante", 1, ClasseCarta::Neutra, "", CategoriaCriatura::Lacaio,
                      Atributos(3, 4), false, false, false);
    Criatura defensor("B", "Defensor", 1, ClasseCarta::Neutra, "", CategoriaCriatura::Lacaio,
                      Atributos(2, 3), false, false, false);
    int danoSofrido = 0;
    int danoCausado = atacante.atacar(defensor, danoSofrido);
    verificador.verificar(defensor.getVida() == 0 && !defensor.estaViva(), "atacante causa dano ao defensor");
    verificador.verificar(atacante.getVida() == 2, "defensor causa dano de volta (dano mutuo)");
    verificador.verificar(danoCausado == 3 && danoSofrido == 2, "atacar() informa o dano causado e o sofrido");
    verificador.verificar(!atacante.podeAtacar(), "depois de atacar, a criatura nao ataca de novo no turno");

    Heroi alvo("Cronos", ClasseHeroi::Tita, 40, 5, 2, 2);
    Criatura atacanteDoHeroi("C", "Atacante", 1, ClasseCarta::Neutra, "", CategoriaCriatura::Lacaio,
                             Atributos(3, 1), false, false, false);
    int danoNoHeroi = atacanteDoHeroi.atacar(alvo);
    verificador.verificar(alvo.getEscudo() == 2 && atacanteDoHeroi.getVida() == 1 && danoNoHeroi == 3,
                          "atacar(Heroi&): so o heroi recebe dano (sobrecarga)");

    // Buff e reiniciar()
    atacante.aplicarBuff(Atributos(1, 1));
    verificador.verificar(atacante.getAtaque() == 4 && atacante.getVida() == 3 && atacante.getVidaMaxima() == 5,
                          "buff +1/+1 soma ataque, vida e vida maxima");
    atacante.curar(10);
    verificador.verificar(atacante.getVida() == 5, "cura vai ate a vida maxima com buff");
    atacante.reiniciar();
    pegaso.reiniciar();
    verificador.verificar(atacante.getAtaque() == 3 && atacante.getVida() == 4 && atacante.podeAtacar(),
                          "reiniciar() volta aos atributos base");
    verificador.verificar(pegaso.estaProtegida() && pegaso.getVida() == 2, "reiniciar() devolve a Protecao");

    // Texto das cartas
    Carta* cerbero = copiaDoCatalogo(catalogo, "D5");
    std::stringstream texto;
    texto << *cerbero;
    verificador.verificar(cerbero->texto() == "Provocar; Ao morrer: causa 2 de dano ao herói inimigo",
                          "texto da carta junta palavras-chave e efeitos");
    verificador.verificar(texto.str() == "Cérbero Carente (6): " + cerbero->texto(),
                          "operator<< escreve nome, custo e texto");

    Carta* velo = copiaDoCatalogo(catalogo, "S4");
    verificador.verificar(velo->texto() == "ganha 2 Dracmas; +1 de renda por 3 turnos",
                          "texto de efeito por N turnos");

    Carta* hoplitaDoCatalogo = copiaDoCatalogo(catalogo, "N1");
    verificador.verificar(cerbero->descricaoTipo() == "Criatura — Monstro"
                              && hoplitaDoCatalogo->descricaoTipo() == "Criatura — Lacaio"
                              && velo->descricaoTipo() == "Feitiço",
                          "descricaoTipo() polimorfico mostra o tipo e a categoria");
    delete cerbero;
    delete velo;
    delete hoplitaDoCatalogo;
}
