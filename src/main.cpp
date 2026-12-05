// ------------------- MITOMAGIA - PONTO DE ENTRADA --- //
// Abre a JanelaPrincipal. Opcao de linha de comando:
//   --semente N   todas as partidas usam a semente N (reproduz uma partida, RNF08)

#include "interface/JanelaPrincipal.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QIcon>
#include <QMessageBox>
#include <QStringList>
#include <QtGlobal>

#include <cstdlib>

// ------------------- CONSTANTES --- //

const char* const OPCAO_SEMENTE = "--semente";

/* Icone da janela (via recursos.qrc): o Qt escolhe a imagem de 16 px do .ico para a barra de titulo e a de 32 px para a de tarefas */
const char* const CAMINHO_ICONE = ":/icone/mitomagia.ico";

// ------------------- LINHA DE COMANDO --- //

/* Le "--semente N" (N >= 0); SEM_SEMENTE se a opcao nao existir ou o numero for invalido */
int lerSemente(const QStringList& argumentos)
{
    for (int i = 0; i + 1 < argumentos.size(); i++) {
        if (argumentos[i] == OPCAO_SEMENTE) {
            bool valida = false;
            int semente = argumentos[i + 1].toInt(&valida);
            if (valida && semente >= 0) {
                return semente;
            }
            qWarning("Semente invalida ignorada: %s", qPrintable(argumentos[i + 1]));
        }
    }
    return SEM_SEMENTE;
}

// ------------------- MAIN --- //

int main(int argc, char* argv[])
{
    QApplication aplicacao(argc, argv);
    aplicacao.setWindowIcon(QIcon(CAMINHO_ICONE));

    // dados/, historico.txt e opcoes.txt ficam junto do executavel
    QDir::setCurrent(QCoreApplication::applicationDirPath());

    JanelaPrincipal janela(lerSemente(QCoreApplication::arguments()));
    if (!janela.dadosCarregados()) {
        QMessageBox::critical(nullptr, "MITOMAGIA",
                              "Não foi possível ler dados/cartas.txt e dados/herois.txt.\n"
                              "Confira a pasta dados junto do executável.");
        return EXIT_FAILURE;
    }
    janela.show();
    return aplicacao.exec();
}
