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

#ifdef Q_OS_LINUX
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#endif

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

#ifdef Q_OS_LINUX
/* Nome do atalho (.desktop) da janela: o Wayland usa para achar o icone. O do
   pacote .deb e o da copia local (instalar_ubuntu.sh) sao diferentes, para
   os dois poderem existir no menu sem um esconder o outro */
const char* const NOME_DESKTOP_SISTEMA = "mitomagia";
const char* const NOME_DESKTOP_LOCAL = "mitomagia-local";
const char* const CARTAS_JUNTO_DO_EXECUTAVEL = "/dados/cartas.txt";
const char* const DADOS_DO_SISTEMA = "/../share/mitomagia/dados";
const char* const ARQUIVO_CARTAS = "/cartas.txt";
const char* const LINK_DADOS = "/dados";
/* Em minusculas, como o pacote: a copia local usa ~/.local/share/MITOMAGIA, e as duas nao se misturam */
const char* const PASTA_DO_USUARIO = "/mitomagia";
#endif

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

// ------------------- PASTA DE TRABALHO --- //

#ifdef Q_OS_LINUX
/* Instalado pelo .deb (dados em /usr/share): trabalha em ~/.local/share/mitomagia, com dados/ ligado aos do sistema; false se nao for o caso */
bool usarPastaDoUsuario(const QString& pastaExecutavel)
{
    QString pastaSistema = QDir::cleanPath(pastaExecutavel + DADOS_DO_SISTEMA);
    if (!QFileInfo::exists(pastaSistema + ARQUIVO_CARTAS)) {
        return false;
    }
    QString baseUsuario = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
    if (baseUsuario.isEmpty()) {
        return false;
    }
    QString pastaUsuario = baseUsuario + PASTA_DO_USUARIO;
    if (!QDir().mkpath(pastaUsuario)) {
        return false;
    }

    // Link quebrado ou de outra instalacao (ex.: /usr/local): aponta de novo para a atual.
    // Uma pasta dados/ de verdade fica como esta: pode ter cartas editadas pelo jogador
    QString linkDados = pastaUsuario + LINK_DADOS;
    QFileInfo infoLink(linkDados);
    QString destinoCerto = QFileInfo(pastaSistema).canonicalFilePath();
    if (infoLink.isSymLink() && infoLink.canonicalFilePath() != destinoCerto) {
        QFile::remove(linkDados);
    }
    if (!QFileInfo::exists(linkDados)) {
        QFile::link(pastaSistema, linkDados);
    }
    QDir::setCurrent(pastaUsuario);
    return true;
}
#endif

/* Pasta onde o jogo le dados/ e grava historico.txt e opcoes.txt; true se for a do usuario (Linux, .deb) */
bool definirPastaDeTrabalho()
{
    QString pastaExecutavel = QCoreApplication::applicationDirPath();
#ifdef Q_OS_LINUX
    // dados/ junto do executavel (build, .tar.gz ou copia local): fica no modo portatil
    if (!QFileInfo::exists(pastaExecutavel + CARTAS_JUNTO_DO_EXECUTAVEL) && usarPastaDoUsuario(pastaExecutavel)) {
        return true;
    }
#endif
    QDir::setCurrent(pastaExecutavel);
    return false;
}

// ------------------- MAIN --- //

int main(int argc, char* argv[])
{
    QApplication aplicacao(argc, argv);
    aplicacao.setWindowIcon(QIcon(CAMINHO_ICONE));
    registrarFontes(aplicacao);

#ifdef Q_OS_LINUX
    if (definirPastaDeTrabalho()) {
        aplicacao.setDesktopFileName(NOME_DESKTOP_SISTEMA);
    } else {
        aplicacao.setDesktopFileName(NOME_DESKTOP_LOCAL);
    }
#else
    definirPastaDeTrabalho();
#endif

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
