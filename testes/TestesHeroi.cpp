#include "Testes.h"

#include "modelo/Heroi.h"

// ------------------- TESTES DO HEROI --- //

void testarHeroi(Verificador& verificador)
{
    verificador.secao("Heroi");

    Heroi zeus("Zeus", ClasseHeroi::Deus, 30, 10, 5, 5);

    int noEscudo = zeus.receberDano(4);
    verificador.verificar(zeus.getEscudo() == 6 && zeus.getVida() == 30, "escudo absorve o dano antes da vida");

    int noEscudoEVida = zeus.receberDano(10);
    verificador.verificar(zeus.getEscudo() == 0 && zeus.getVida() == 26,
                          "dano maior que o escudo: o restante vai para a vida");
    verificador.verificar(noEscudo == 4 && noEscudoEVida == 10,
                          "receberDano() devolve o dano efetivo, somando escudo e vida");

    zeus.curar(10);
    verificador.verificar(zeus.getVida() == 30 && zeus.getEscudo() == 0,
                          "cura nao passa da vida maxima e nao regenera escudo");

    verificador.verificar(!zeus.podeUsarPoder(4) && zeus.podeUsarPoder(5), "poder exige Dracmas suficientes");
    zeus.marcarPoderUsado();
    verificador.verificar(!zeus.podeUsarPoder(10), "poder so pode ser usado 1 vez por turno");
    zeus.novoTurno();
    verificador.verificar(zeus.podeUsarPoder(5), "poder e liberado no turno seguinte");

    int alemDaVida = zeus.receberDano(100);
    verificador.verificar(zeus.getVida() == 0 && !zeus.estaVivo(), "vida nao fica negativa e o heroi morre");
    verificador.verificar(alemDaVida == 30, "o dano que passa da vida restante nao conta como dano efetivo");
}
