// ------------------- MITOMAGIA - PONTO DE ENTRADA --- //
// Abre a JanelaPrincipal. Opcao de linha de comando:
//   --semente N   todas as partidas usam a semente N (reproduz uma partida, RNF08)

#include "interface/Estilo.h"
#include "interface/JanelaPrincipal.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFont>
#include <QFontDatabase>
#include <QIcon>
#include <QMessageBox>
#include <QStringList>
#include <QtGlobal>

#include <cstdlib>

// ------------------- CONSTANTES --- //

const char* const OPCAO_SEMENTE = "--semente";

/* Icone da janela (via recursos.qrc): o Qt escolhe a imagem de 16 px do .ico para a barra de titulo e a de 32 px para a de tarefas */
const char* const CAMINHO_ICONE = ":/icone/mitomagia.ico";

/* Fontes embutidas pelo recursos.qrc (recursos/fontes/, licenca SIL OFL 1.1) */
const char* const FONTE_CINZEL_REGULAR = ":/fontes/Cinzel-Regular.ttf";
const char* const FONTE_CINZEL_BOLD = ":/fontes/Cinzel-Bold.ttf";
const char* const FONTE_CINZEL_BLACK = ":/fontes/Cinzel-Black.ttf";
const char* const FONTE_NUNITO_REGULAR = ":/fontes/Nunito-Regular.ttf";
const char* const FONTE_NUNITO_BOLD = ":/fontes/Nunito-Bold.ttf";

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

// ------------------- FONTES --- //

/* Registra uma fonte embutida. Se o arquivo nao carregar, avisa uma vez e o Qt
   usa a fonte do sistema no lugar dela; se a familia vier com outro nome, as
   constantes FAMILIA_* do Estilo.h precisam acompanhar */
void registrarFonte(const char* caminho, const char* familiaEsperada)
{
    int identificador = QFontDatabase::addApplicationFont(caminho);
    if (identificador < 0) {
        qWarning("[aviso] fonte %s nao carregou: o jogo usa a fonte do sistema", caminho);
        return;
    }
    QStringList familias = QFontDatabase::applicationFontFamilies(identificador);
    if (!familias.contains(familiaEsperada)) {
        qWarning("[aviso] fonte %s registrada como \"%s\", e nao \"%s\" (Estilo.h)", caminho,
                 qPrintable(familias.join(", ")), familiaEsperada);
    }
}

/* Antes de criar a janela: as telas montam os textos ja com as fontes novas */
void registrarFontes(QApplication& aplicacao)
{
    registrarFonte(FONTE_CINZEL_REGULAR, FAMILIA_TITULOS);
    registrarFonte(FONTE_CINZEL_BOLD, FAMILIA_TITULOS);
    registrarFonte(FONTE_CINZEL_BLACK, FAMILIA_DESTAQUE);
    registrarFonte(FONTE_NUNITO_REGULAR, FAMILIA_TEXTO);
    registrarFonte(FONTE_NUNITO_BOLD, FAMILIA_TEXTO);

    // Fonte padrao de todos os widgets: a Nunito, no tamanho padrao do sistema
    QFont padrao = aplicacao.font();
    padrao.setFamily(FAMILIA_TEXTO);
    aplicacao.setFont(padrao);
}

// ------------------- MAIN --- //

int main(int argc, char* argv[])
{
    QApplication aplicacao(argc, argv);
    aplicacao.setWindowIcon(QIcon(CAMINHO_ICONE));
    registrarFontes(aplicacao);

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
    janela.conferirGravacao();
    return aplicacao.exec();
}
