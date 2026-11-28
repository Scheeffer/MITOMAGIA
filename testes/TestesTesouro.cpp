#include "Testes.h"

#include "modelo/Criatura.h"
#include "modelo/ModificadorRenda.h"
#include "modelo/Tesouro.h"

// ------------------- CONSTANTES --- //

const int TURNOS_SIMULADOS = 8;
const int RENDA_MAXIMA_ESPERADA = 6;
const int ESTOQUE_MAXIMO_ESPERADO = 10;

// ------------------- TESTES DO TESOURO --- //

/* Zera o estoque e inicia um turno: o estoque passa a ser a renda recebida */
int rendaRecebidaNoTurno(Tesouro& tesouro)
{
    tesouro.pagar(tesouro.getEstoque());
    tesouro.iniciarTurno();
    return tesouro.getEstoque();
}

void testarTesouro(Verificador& verificador)
{
    verificador.secao("Tesouro e Dracmas");

    // Renda sobe de 1 a 6 e estaciona; estoque nao passa de 10
    Tesouro tesouro;
    bool rendaCorreta = true;
    for (int turno = 1; turno <= TURNOS_SIMULADOS; turno++) {
        tesouro.iniciarTurno();
        int esperada = (turno < RENDA_MAXIMA_ESPERADA) ? turno : RENDA_MAXIMA_ESPERADA;
        if (tesouro.getRenda() != esperada) {
            rendaCorreta = false;
        }
    }
    verificador.verificar(rendaCorreta, "renda sobe de 1 a 6 e estaciona em 6");
    verificador.verificar(tesouro.getEstoque() == ESTOQUE_MAXIMO_ESPERADO,
                          "estoque acumulado nao passa de 10");

    tesouro.receber(5);
    verificador.verificar(tesouro.getEstoque() == ESTOQUE_MAXIMO_ESPERADO, "receber() com estoque cheio perde o excedente");

    verificador.verificar(!tesouro.pagar(11) && tesouro.getEstoque() == 10,
                          "pagar() recusa sem Dracmas suficientes e nada muda");
    verificador.verificar(tesouro.pagar(3) && tesouro.getEstoque() == 7, "pagar(3) desconta do estoque");
    verificador.verificar(tesouro.retirar(20) == 7 && tesouro.getEstoque() == 0,
                          "retirar() so tira o que existe (roubo)");

    // Modificador por N turnos expira
    Tesouro porTurnos;
    porTurnos.iniciarTurno();
    porTurnos.adicionarModificador(ModificadorRenda(1, 3));
    int primeira = rendaRecebidaNoTurno(porTurnos);
    int segunda = rendaRecebidaNoTurno(porTurnos);
    int terceira = rendaRecebidaNoTurno(porTurnos);
    int quarta = rendaRecebidaNoTurno(porTurnos);
    verificador.verificar(primeira == 3 && segunda == 4 && terceira == 5,
                          "+1 de renda por 3 turnos vale nos 3 turnos seguintes");
    verificador.verificar(quarta == 5 && porTurnos.getModificadores().empty(),
                          "modificador por N turnos expira depois do ultimo turno");

    // Limites da renda efetiva
    Tesouro minimo;
    minimo.iniciarTurno();
    minimo.adicionarModificador(ModificadorRenda(-1, 2));
    verificador.verificar(minimo.rendaEfetiva() == 1, "renda efetiva nunca fica abaixo de 1");

    Tesouro maximo;
    for (int i = 0; i < TURNOS_SIMULADOS; i++) {
        maximo.iniciarTurno();
    }
    maximo.adicionarModificador(ModificadorRenda(1, 2));
    verificador.verificar(maximo.rendaEfetiva() == RENDA_MAXIMA_ESPERADA, "renda efetiva nunca passa de 6");

    // Modificador "enquanto na mesa" so sai quando a criatura sai
    Criatura origem("D3", "Sacerdote Dizimista", 3, ClasseCarta::Deus, "", CategoriaCriatura::Lacaio,
                    Atributos(2, 3), false, false, false);
    Tesouro naMesa;
    naMesa.iniciarTurno();
    naMesa.adicionarModificador(ModificadorRenda(1, &origem));
    for (int i = 0; i < TURNOS_SIMULADOS; i++) {
        naMesa.iniciarTurno();
    }
    verificador.verificar(naMesa.getModificadores().size() == 1,
                          "modificador enquanto na mesa nao expira com os turnos");
    naMesa.removerModificadoresDe(&origem);
    verificador.verificar(naMesa.getModificadores().empty(),
                          "removerModificadoresDe() tira o modificador da criatura");
}
