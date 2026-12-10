#include "Testes.h"

#include "DadosDeTeste.h"

#include "modelo/Carta.h"
#include "modelo/Enumeracoes.h"
#include "modelo/JogadorHumano.h"
#include "modelo/Partida.h"
#include "persistencia/Campos.h"
#include "persistencia/Catalogo.h"
#include "persistencia/Historico.h"
#include "persistencia/Opcoes.h"
#include "persistencia/RegistroPartida.h"

#include <cstdio>
#include <fstream>
#include <sstream>

// ------------------- CONSTANTES --- //

// Arquivos reais, copiados pelo CMake para junto do executavel
const char* const ARQUIVO_CARTAS = "dados/cartas.txt";
const char* const ARQUIVO_HEROIS = "dados/herois.txt";

// Arquivos temporarios criados e apagados pelos testes
const char* const TESTE_CARTAS = "teste_cartas.txt";
const char* const TESTE_HEROIS = "teste_herois.txt";
const char* const TESTE_HISTORICO = "teste_historico.txt";
const char* const TESTE_OPCOES = "teste_opcoes.txt";
const char* const ARQUIVO_INEXISTENTE = "nao_existe.txt";
const char* const ARQUIVO_EM_PASTA_INEXISTENTE = "pasta_que_nao_existe/arquivo.txt";

const int CARTAS_DO_CATALOGO = 40;
const int HEROIS_DA_V1 = 9;
const int CARTAS_POR_CLASSE_NO_DECK = 10;
const int PARTIDAS_COM_ARQUIVOS = 10;
const int LIMITE_TURNOS_ARQUIVOS = 200;
const int LIMITE_ACOES_ARQUIVOS = 50;

// ------------------- AUXILIARES --- //

/* Cria um arquivo de texto com o conteudo dado */
void escreverArquivo(const std::string& caminho, const std::string& conteudo)
{
    std::ofstream arquivo(caminho);
    arquivo << conteudo;
}

/* Modelo do catalogo pelo id; nullptr se nao existir */
const Carta* modeloPorId(const Catalogo& catalogo, const std::string& id)
{
    for (int i = 0; i < catalogo.quantidadeModelos(); i++) {
        if (catalogo.modeloEm(i)->getId() == id) {
            return catalogo.modeloEm(i);
        }
    }
    return nullptr;
}

/* Mesmos dados impressos: nome, tipo, classe, custo, ataque/vida, texto e frase */
bool mesmaCarta(const Carta& esperada, const Carta& lida)
{
    return esperada.getNome() == lida.getNome() && esperada.tipo() == lida.tipo()
        && esperada.getClasse() == lida.getClasse() && esperada.getCusto() == lida.getCusto()
        && esperada.getAtributos() == lida.getAtributos() && esperada.texto() == lida.texto()
        && esperada.getFrase() == lida.getFrase();
}

bool mesmoHeroi(const Heroi& esperado, const Heroi& lido)
{
    return esperado.getPersonagem() == lido.getPersonagem() && esperado.getClasse() == lido.getClasse()
        && esperado.getVidaMaxima() == lido.getVidaMaxima() && esperado.getEscudo() == lido.getEscudo()
        && esperado.getDanoPoder() == lido.getDanoPoder() && esperado.getCustoPoder() == lido.getCustoPoder();
}

// ------------------- CONVERSOES E CAMPOS --- //

void testarConversoes(Verificador& verificador)
{
    ClasseHeroi classe = ClasseHeroi::Deus;
    TipoAlvo alvo = TipoAlvo::Nenhum;
    ResultadoPartida resultado = ResultadoPartida::EmAndamento;
    verificador.verificar(deTexto(paraTexto(ClasseHeroi::Tita), classe) && classe == ClasseHeroi::Tita,
                          "paraTexto/deTexto: ida e volta de ClasseHeroi");
    verificador.verificar(deTexto(paraTexto(TipoAlvo::CriaturaAliada), alvo) && alvo == TipoAlvo::CriaturaAliada,
                          "paraTexto/deTexto: ida e volta de TipoAlvo");
    verificador.verificar(deTexto("Derrota", resultado) && resultado == ResultadoPartida::Derrota,
                          "deTexto le ResultadoPartida");
    verificador.verificar(!deTexto("Titã", classe) && classe == ClasseHeroi::Tita,
                          "deTexto recusa texto desconhecido e nao altera a saida");

    std::vector<std::string> campos = separarCampos(" a ; b ;", SEPARADOR_CAMPOS);
    verificador.verificar(campos.size() == 3 && campos[0] == "a" && campos[1] == "b" && campos[2].empty(),
                          "separarCampos limpa espacos e mantem o campo vazio final");

    int numero = 0;
    verificador.verificar(lerInteiro("12", numero) && numero == 12 && lerInteiro("-3", numero) && numero == -3,
                          "lerInteiro aceita inteiros com e sem sinal");
    verificador.verificar(!lerInteiro("1a", numero) && !lerInteiro("", numero) && !lerInteiro("9999999", numero)
                              && numero == -3,
                          "lerInteiro recusa texto invalido sem chamar std::stoi (sem excecao)");
}

// ------------------- CATALOGO --- //

void testarCatalogoDosArquivos(Verificador& verificador)
{
    Catalogo lido;
    bool abriu = lido.carregar(ARQUIVO_CARTAS, ARQUIVO_HEROIS);
    verificador.verificar(abriu, "carregar() abre dados/cartas.txt e dados/herois.txt");
    verificador.verificar(lido.quantidadeModelos() == CARTAS_DO_CATALOGO, "carrega as 40 cartas");
    verificador.verificar(lido.quantidadeHerois() == HEROIS_DA_V1, "carrega os 9 personagens");

    // Os valores do arquivo devem ser identicos aos do documento de projeto (DadosDeTeste)
    Catalogo esperado;
    preencherCatalogo(esperado);
    int cartasIguais = 0;
    for (int i = 0; i < esperado.quantidadeModelos(); i++) {
        const Carta* carta = esperado.modeloEm(i);
        const Carta* doArquivo = modeloPorId(lido, carta->getId());
        if (doArquivo != nullptr && mesmaCarta(*carta, *doArquivo)) {
            cartasIguais++;
        } else {
            verificador.verificar(false, "carta diferente do documento: " + carta->getId());
        }
    }
    verificador.verificar(cartasIguais == CARTAS_DO_CATALOGO, "as 40 cartas do arquivo batem com a secao 6");

    int heroisIguais = 0;
    for (int i = 0; i < esperado.quantidadeHerois() && i < lido.quantidadeHerois(); i++) {
        if (mesmoHeroi(esperado.heroiEm(i), lido.heroiEm(i))) {
            heroisIguais++;
        }
    }
    verificador.verificar(heroisIguais == HEROIS_DA_V1, "os 9 personagens batem com a secao 5.3");

    // Deck = 10 neutras + 10 da classe, para cada classe
    std::vector<ClasseHeroi> classes;
    classes.push_back(ClasseHeroi::Deus);
    classes.push_back(ClasseHeroi::Semideus);
    classes.push_back(ClasseHeroi::Tita);
    std::vector<ClasseCarta> cartasDaClasse;
    cartasDaClasse.push_back(ClasseCarta::Deus);
    cartasDaClasse.push_back(ClasseCarta::Semideus);
    cartasDaClasse.push_back(ClasseCarta::Tita);
    bool decksCorretos = true;
    for (int c = 0; c < static_cast<int>(classes.size()); c++) {
        JogadorHumano jogador("Teste", lido.heroiEm(0));
        lido.montarDeck(jogador, classes[c]);
        int neutras = 0;
        int daClasse = 0;
        for (int i = 0; i < jogador.getDeck().quantidade(); i++) {
            ClasseCarta classe = jogador.getDeck().cartaEm(i)->getClasse();
            if (classe == ClasseCarta::Neutra) {
                neutras++;
            } else if (classe == cartasDaClasse[c]) {
                daClasse++;
            }
        }
        if (neutras != CARTAS_POR_CLASSE_NO_DECK || daClasse != CARTAS_POR_CLASSE_NO_DECK) {
            decksCorretos = false;
        }
    }
    verificador.verificar(decksCorretos, "montarDeck: 10 neutras + 10 da classe, para as 3 classes");

    // Partidas completas com as cartas lidas do arquivo
    bool iaVenceu = true;
    for (int semente = 1; semente <= PARTIDAS_COM_ARQUIVOS; semente++) {
        Partida partida(lido, lido.heroiEm(semente % lido.quantidadeHerois()).getPersonagem(), semente);
        partida.iniciar();
        partida.iniciarTurno();
        while (!partida.terminou() && partida.getTurno() < LIMITE_TURNOS_ARQUIVOS) {
            int acoes = 0;
            while (!partida.ehVezDoHumano() && acoes < LIMITE_ACOES_ARQUIVOS
                   && partida.getIA().executarProximaAcao(partida)) {
                acoes++;
            }
            partida.encerrarTurno();
        }
        if (partida.getResultado() != ResultadoPartida::Derrota) {
            iaVenceu = false;
        }
    }
    verificador.verificar(iaVenceu, "10 partidas com as cartas do arquivo terminam com vitoria da IA");
}

void testarLinhasInvalidas(Verificador& verificador)
{
    escreverArquivo(TESTE_CARTAS,
        "# comentario\n"
        "\n"
        "A1;Carta Boa;Criatura;Lacaio;Neutra;1;1;1;Provocar;-;\n"
        "A2;Feitico Bom;Feitico;-;Deus;2;-;-;-;AoJogar:Dano:2:Escolhido\n"
        "A3;Poucas Colunas;Criatura;Lacaio\n"
        "A4;Tipo Errado;Armadilha;-;Neutra;1;-;-;-;-;\n"
        "A5;Custo Errado;Criatura;Lacaio;Neutra;abc;1;1;-;-;\n"
        "A6;Gatilho Errado;Feitico;-;Neutra;1;-;-;-;AoMorrer:Dano:2:Escolhido;\n"
        "A7;Efeito Errado;Criatura;Lacaio;Neutra;1;1;1;-;AoMorrer:Dano;\n"
        "A1;Id Repetido;Criatura;Lacaio;Neutra;1;1;1;-;-;\n"
        "A8;Palavra Errada;Criatura;Lacaio;Neutra;1;1;1;Voar;-;\n");
    escreverArquivo(TESTE_HEROIS,
        "PERSONAGEM;Antes da Classe;Deus\n"
        "CLASSE;Deus;30;10;5;5\n"
        "PERSONAGEM;Sem Classe;Tita\n"
        "PERSONAGEM;Classe Errada;Bicho\n"
        "OUTRA;linha;qualquer\n"
        "CLASSE;Semideus;vinte;15;2;1\n");

    Catalogo catalogo;
    bool abriu = catalogo.carregar(TESTE_CARTAS, TESTE_HEROIS);
    verificador.verificar(abriu && catalogo.quantidadeModelos() == 2,
                          "linhas invalidas de cartas sao ignoradas; as validas sao lidas");
    verificador.verificar(catalogo.quantidadeHerois() == 1 && catalogo.heroiEm(0).getPersonagem() == "Antes da Classe"
                              && catalogo.heroiEm(0).getVidaMaxima() == 30,
                          "herois: ordem das linhas nao importa e linhas invalidas sao ignoradas");

    Catalogo semArquivo;
    verificador.verificar(!semArquivo.carregar(ARQUIVO_INEXISTENTE, ARQUIVO_INEXISTENTE),
                          "carregar() devolve false se o arquivo nao abrir");

    std::remove(TESTE_CARTAS);
    std::remove(TESTE_HEROIS);
}

// ------------------- HISTORICO --- //

void testarHistorico(Verificador& verificador)
{
    RegistroPartida primeira("28/11/2026 21:40", "Zeus", ClasseHeroi::Deus, "Cronos", ResultadoPartida::Vitoria, 14);
    std::stringstream linha;
    linha << primeira;
    verificador.verificar(linha.str() == "28/11/2026 21:40;Zeus;Deus;Cronos;Vitoria;14",
                          "operator<< grava o registro no formato da linha");

    RegistroPartida relida(linha.str());
    verificador.verificar(relida.ehValido() && relida.getHeroiJogador() == "Zeus" && relida.getHeroiIA() == "Cronos"
                              && relida.getClasseJogador() == ClasseHeroi::Deus
                              && relida.getResultado() == ResultadoPartida::Vitoria && relida.getTurnos() == 14,
                          "RegistroPartida(linha) le o que o operator<< gravou");
    verificador.verificar(!RegistroPartida("data;Zeus;Deus;Cronos;Vitoria").ehValido()
                              && !RegistroPartida("data;Zeus;Deus;Cronos;Talvez;3").ehValido(),
                          "linha mal formada gera registro invalido (sem excecao)");

    Historico historico;
    historico.registrar(primeira);
    historico.registrar(RegistroPartida("28/11/2026 22:00", "Hades", ClasseHeroi::Deus, "Perseu",
                                        ResultadoPartida::Derrota, 9));
    historico.registrar(RegistroPartida("29/11/2026 10:15", "Perseu", ClasseHeroi::Semideus, "Zeus",
                                        ResultadoPartida::Vitoria, 11));
    historico.registrar(RegistroPartida("29/11/2026 11:30", "Zeus", ClasseHeroi::Deus, "Oceano",
                                        ResultadoPartida::Vitoria, 20));
    historico.registrar(RegistroPartida("29/11/2026 12:00", "Zeus", ClasseHeroi::Deus, "Oceano",
                                        ResultadoPartida::EmAndamento, 3));
    verificador.verificar(historico.quantidade() == 4, "registrar() recusa partida em andamento");

    bool salvou = historico.salvar(TESTE_HISTORICO);
    std::ofstream acrescentar(TESTE_HISTORICO, std::ios::app);
    acrescentar << "linha estragada sem campos\n";
    acrescentar.close();

    Historico lido;
    bool carregou = lido.carregar(TESTE_HISTORICO);
    verificador.verificar(salvou && carregou && lido.quantidade() == 4,
                          "gravar e reler o historico (linha estragada e ignorada)");
    verificador.verificar(lido.registroEm(0).getData() == "28/11/2026 21:40" && lido.registroEm(3).getTurnos() == 20,
                          "registros relidos na mesma ordem e com os mesmos dados");

    verificador.verificar(lido.vitorias(ClasseHeroi::Deus) == 2 && lido.derrotas(ClasseHeroi::Deus) == 1,
                          "estatisticas por classe: Deus 2 vitorias e 1 derrota");
    verificador.verificar(lido.vitorias(ClasseHeroi::Semideus) == 1 && lido.derrotas(ClasseHeroi::Semideus) == 0
                              && lido.vitorias(ClasseHeroi::Tita) == 0,
                          "estatisticas por classe: Semideus e Tita");
    verificador.verificar(lido.vitorias("Zeus") == 2 && lido.derrotas("Hades") == 1,
                          "estatisticas por personagem (sobrecarga de vitorias/derrotas)");

    Historico vazio;
    verificador.verificar(!vazio.carregar(ARQUIVO_INEXISTENTE) && vazio.quantidade() == 0,
                          "historico inexistente (primeira execucao): carregar() devolve false e fica vazio");

    // Pasta sem permissao de gravacao: a interface pergunta antes e avisa uma vez
    Historico depoisDoTeste;
    bool podeGravar = lido.podeGravar(TESTE_HISTORICO);
    depoisDoTeste.carregar(TESTE_HISTORICO);
    verificador.verificar(podeGravar && depoisDoTeste.quantidade() == 4,
                          "podeGravar() responde sim e nao apaga as partidas gravadas");
    verificador.verificar(!lido.podeGravar(ARQUIVO_EM_PASTA_INEXISTENTE) && !lido.salvar(ARQUIVO_EM_PASTA_INEXISTENTE),
                          "sem poder gravar: podeGravar() e salvar() do historico devolvem false");

    std::remove(TESTE_HISTORICO);
}

// ------------------- OPCOES --- //

void testarOpcoes(Verificador& verificador)
{
    Opcoes opcoes;
    verificador.verificar(opcoes.getPausaIA() == 1000, "pausa da IA comeca em 1000 ms");
    opcoes.setPausaIA(50);
    verificador.verificar(opcoes.getPausaIA() == 200, "pausa abaixo do minimo vira 200 ms");
    opcoes.setPausaIA(9000);
    verificador.verificar(opcoes.getPausaIA() == 5000, "pausa acima do maximo vira 5000 ms");
    verificador.verificar(opcoes.getPausaIAMinima() == 200 && opcoes.getPausaIAMaxima() == 5000,
                          "a faixa da pausa e informada para a interface");

    opcoes.setPausaIA(1500);
    bool salvou = opcoes.salvar(TESTE_OPCOES);
    Opcoes lidas;
    bool carregou = lidas.carregar(TESTE_OPCOES);
    verificador.verificar(salvou && carregou && lidas.getPausaIA() == 1500, "gravar e reler as opcoes");

    escreverArquivo(TESTE_OPCOES, "volume;10\npausaIA;abc\npausaIA;700\n");
    Opcoes comErros;
    comErros.carregar(TESTE_OPCOES);
    verificador.verificar(comErros.getPausaIA() == 700, "opcao desconhecida ou valor invalido e ignorado");

    Opcoes semArquivo;
    verificador.verificar(!semArquivo.carregar(ARQUIVO_INEXISTENTE) && semArquivo.getPausaIA() == 1000,
                          "sem opcoes.txt ficam os valores padrao");
    verificador.verificar(!semArquivo.salvar(ARQUIVO_EM_PASTA_INEXISTENTE),
                          "sem poder gravar: salvar() das opcoes devolve false");

    // Relogio do turno (Tela de Opcoes completa, v1.1)
    Opcoes relogio;
    verificador.verificar(relogio.getRelogioLigado(), "o relogio do turno comeca ligado");
    relogio.setRelogioLigado(false);
    Opcoes relidas;
    bool gravouRelogio = relogio.salvar(TESTE_OPCOES);
    bool leuRelogio = relidas.carregar(TESTE_OPCOES);
    verificador.verificar(gravouRelogio && leuRelogio && !relidas.getRelogioLigado(),
                          "gravar e reler o relogio desligado");

    escreverArquivo(TESTE_OPCOES, "# opcoes.txt da v1\npausaIA;1500\n");
    Opcoes antigas;
    antigas.carregar(TESTE_OPCOES);
    verificador.verificar(antigas.getRelogioLigado() && antigas.getPausaIA() == 1500,
                          "opcoes.txt antigo, sem a chave do relogio: o relogio fica ligado e a pausa e lida");

    escreverArquivo(TESTE_OPCOES, "relogioLigado;2\nrelogioLigado;sim\n");
    Opcoes valorEstranho;
    valorEstranho.carregar(TESTE_OPCOES);
    verificador.verificar(valorEstranho.getRelogioLigado(), "valor do relogio diferente de 0 ou 1 e ignorado");

    std::remove(TESTE_OPCOES);
}

// ------------------- PONTO DE ENTRADA DO GRUPO --- //

void testarPersistencia(Verificador& verificador)
{
    verificador.secao("Persistencia: conversoes e campos");
    testarConversoes(verificador);

    verificador.secao("Persistencia: catalogo (cartas.txt e herois.txt)");
    testarCatalogoDosArquivos(verificador);
    testarLinhasInvalidas(verificador);

    verificador.secao("Persistencia: historico");
    testarHistorico(verificador);

    verificador.secao("Persistencia: opcoes");
    testarOpcoes(verificador);
}
