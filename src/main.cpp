// ------------------- MITOMAGIA - PONTO DE ENTRADA --- //
// Etapa 1: apenas abre uma janela vazia para validar o build com o Qt Widgets.
// A JanelaPrincipal (com as telas) entra na Etapa 3.

#include <QApplication>
#include <QMainWindow>

// ------------------- CONSTANTES --- //

const int LARGURA_JANELA = 1366;
const int ALTURA_JANELA = 768;

// ------------------- MAIN --- //

int main(int argc, char* argv[])
{
    QApplication aplicacao(argc, argv);

    QMainWindow janela;
    janela.setWindowTitle("MITOMAGIA");
    janela.resize(LARGURA_JANELA, ALTURA_JANELA);
    janela.show();

    return aplicacao.exec();
}
