#include "DadosDeTeste.h"

#include "modelo/Criatura.h"
#include "modelo/Feitico.h"
#include "modelo/Jogador.h"
#include "persistencia/Catalogo.h"

// ------------------- AUXILIARES DE MONTAGEM --- //

/* Caminho previsto da arte: recursos/arte/cartas/<id>.png */
std::string arteDaCarta(const std::string& id)
{
    return "cartas/" + id + ".png";
}

Criatura* criaturaDoCatalogo(const std::string& id, const std::string& nome, ClasseCarta classe,
                             CategoriaCriatura categoria, int custo, int ataque, int vida,
                             bool provocar, bool investida, bool protecao)
{
    return new Criatura(id, nome, custo, classe, arteDaCarta(id), categoria, Atributos(ataque, vida),
                        provocar, investida, protecao);
}

Feitico* feiticoDoCatalogo(const std::string& id, const std::string& nome, ClasseCarta classe, int custo)
{
    return new Feitico(id, nome, custo, classe, arteDaCarta(id));
}

// ------------------- CATALOGO DA V1 --- //

void preencherCatalogo(Catalogo& catalogo)
{
    const CategoriaCriatura LACAIO = CategoriaCriatura::Lacaio;
    const CategoriaCriatura MONSTRO = CategoriaCriatura::Monstro;

    // Neutras
    Criatura* hoplita = criaturaDoCatalogo("N1", "Hoplita Estagiário", ClasseCarta::Neutra, LACAIO,
                                           1, 1, 2, true, false, false);
    hoplita->setFrase("ainda está lendo o manual do escudo");
    catalogo.adicionarModelo(hoplita);

    Criatura* mercador = criaturaDoCatalogo("N2", "Mercador de Azeite", ClasseCarta::Neutra, LACAIO,
                                            2, 1, 3, false, false, false);
    mercador->adicionarEfeito(Efeito(TipoEfeito::GanharDracmas, 2, Gatilho::AoEntrarEmCampo, TipoAlvo::Nenhum));
    catalogo.adicionarModelo(mercador);

    Criatura* centauro = criaturaDoCatalogo("N3", "Centauro Atrasado", ClasseCarta::Neutra, MONSTRO,
                                            4, 4, 3, false, true, false);
    centauro->setFrase("chega correndo, como sempre");
    catalogo.adicionarModelo(centauro);

    Feitico* oraculo = feiticoDoCatalogo("N4", "Oráculo com Spoiler", ClasseCarta::Neutra, 2);
    oraculo->adicionarEfeito(Efeito(TipoEfeito::ComprarCarta, 2, Gatilho::AoJogar, TipoAlvo::Nenhum));
    catalogo.adicionarModelo(oraculo);

    Feitico* imposto = feiticoDoCatalogo("N5", "Imposto do Olimpo", ClasseCarta::Neutra, 3);
    imposto->adicionarEfeito(Efeito(TipoEfeito::RoubarDracmas, 3, Gatilho::AoJogar, TipoAlvo::HeroiInimigo));
    catalogo.adicionarModelo(imposto);

    // Deus
    Feitico* raio = feiticoDoCatalogo("D1", "Raio Mal Calibrado", ClasseCarta::Deus, 3);
    raio->adicionarEfeito(Efeito(TipoEfeito::Dano, 4, Gatilho::AoJogar, TipoAlvo::Escolhido));
    catalogo.adicionarModelo(raio);

    Feitico* nectar = feiticoDoCatalogo("D2", "Néctar Vencido", ClasseCarta::Deus, 2);
    nectar->adicionarEfeito(Efeito(TipoEfeito::Cura, 5, Gatilho::AoJogar, TipoAlvo::Escolhido));
    catalogo.adicionarModelo(nectar);

    Criatura* sacerdote = criaturaDoCatalogo("D3", "Sacerdote Dizimista", ClasseCarta::Deus, LACAIO,
                                             3, 2, 3, false, false, false);
    sacerdote->adicionarEfeito(Efeito(TipoEfeito::AumentarRenda, 1, Gatilho::EnquantoNaMesa, TipoAlvo::Nenhum));
    catalogo.adicionarModelo(sacerdote);

    Criatura* ciclope = criaturaDoCatalogo("D4", "Ciclope Ferreiro", ClasseCarta::Deus, MONSTRO,
                                           5, 4, 6, false, false, false);
    ciclope->adicionarEfeito(Efeito(Atributos(2, 0), Gatilho::AoEntrarEmCampo, TipoAlvo::CriaturaAliada));
    catalogo.adicionarModelo(ciclope);

    Criatura* cerbero = criaturaDoCatalogo("D5", "Cérbero Carente", ClasseCarta::Deus, MONSTRO,
                                           6, 5, 5, true, false, false);
    cerbero->adicionarEfeito(Efeito(TipoEfeito::Dano, 2, Gatilho::AoMorrer, TipoAlvo::HeroiInimigo));
    catalogo.adicionarModelo(cerbero);

    // Semideus
    catalogo.adicionarModelo(criaturaDoCatalogo("S1", "Argonauta Remador", ClasseCarta::Semideus, LACAIO,
                                                1, 2, 1, false, true, false));

    Feitico* treino = feiticoDoCatalogo("S2", "Treino com Quíron", ClasseCarta::Semideus, 1);
    treino->adicionarEfeito(Efeito(Atributos(1, 1), Gatilho::AoJogar, TipoAlvo::CriaturaAliada));
    catalogo.adicionarModelo(treino);

    catalogo.adicionarModelo(criaturaDoCatalogo("S3", "Pégaso sem Freio", ClasseCarta::Semideus, MONSTRO,
                                                3, 3, 2, false, true, true));

    Feitico* velo = feiticoDoCatalogo("S4", "Velo de Ouro Falsificado", ClasseCarta::Semideus, 4);
    velo->adicionarEfeito(Efeito(TipoEfeito::GanharDracmas, 2, Gatilho::AoJogar, TipoAlvo::Nenhum));
    velo->adicionarEfeito(Efeito(TipoEfeito::AumentarRenda, 1, Gatilho::AoJogar, TipoAlvo::Nenhum, 3));
    catalogo.adicionarModelo(velo);

    Criatura* hidra = criaturaDoCatalogo("S5", "Hidra Indecisa", ClasseCarta::Semideus, MONSTRO,
                                         5, 3, 6, false, false, false);
    hidra->adicionarEfeito(Efeito(TipoEfeito::ComprarCarta, 1, Gatilho::AoMorrer, TipoAlvo::Nenhum));
    hidra->setFrase("cresceu outra cabeça");
    catalogo.adicionarModelo(hidra);

    // Tita
    catalogo.adicionarModelo(criaturaDoCatalogo("T1", "Carregador de Céu Júnior", ClasseCarta::Tita, LACAIO,
                                                2, 1, 3, true, false, false));

    Criatura* ninfa = criaturaDoCatalogo("T2", "Ninfa de Oceano", ClasseCarta::Tita, LACAIO,
                                         2, 2, 2, false, false, false);
    ninfa->adicionarEfeito(Efeito(TipoEfeito::Cura, 3, Gatilho::AoEntrarEmCampo, TipoAlvo::ProprioHeroi));
    catalogo.adicionarModelo(ninfa);

    Feitico* fogo = feiticoDoCatalogo("T3", "Fogo de Prometeu (Sem Nota)", ClasseCarta::Tita, 3);
    fogo->adicionarEfeito(Efeito(TipoEfeito::Dano, 3, Gatilho::AoJogar, TipoAlvo::CriaturaEscolhida));
    fogo->adicionarEfeito(Efeito(TipoEfeito::ComprarCarta, 1, Gatilho::AoJogar, TipoAlvo::Nenhum));
    catalogo.adicionarModelo(fogo);

    Feitico* lanche = feiticoDoCatalogo("T4", "Hora do Lanche de Cronos", ClasseCarta::Tita, 4);
    lanche->adicionarEfeito(Efeito(TipoEfeito::Dano, 2, Gatilho::AoJogar, TipoAlvo::Escolhido));
    lanche->adicionarEfeito(Efeito(TipoEfeito::ReduzirRenda, 1, Gatilho::AoJogar, TipoAlvo::HeroiInimigo, 2));
    catalogo.adicionarModelo(lanche);

    catalogo.adicionarModelo(criaturaDoCatalogo("T5", "Talos, o Portão de Bronze", ClasseCarta::Tita, MONSTRO,
                                                6, 4, 6, true, false, false));

    // Herois (secao 5.3): vida, escudo, dano do poder, custo do poder
    catalogo.adicionarHeroi(Heroi("Zeus", ClasseHeroi::Deus, 30, 10, 5, 5));
    catalogo.adicionarHeroi(Heroi("Poseidon", ClasseHeroi::Deus, 30, 10, 5, 5));
    catalogo.adicionarHeroi(Heroi("Hades", ClasseHeroi::Deus, 30, 10, 5, 5));
    catalogo.adicionarHeroi(Heroi("Hércules", ClasseHeroi::Semideus, 20, 15, 2, 1));
    catalogo.adicionarHeroi(Heroi("Perseu", ClasseHeroi::Semideus, 20, 15, 2, 1));
    catalogo.adicionarHeroi(Heroi("Jasão", ClasseHeroi::Semideus, 20, 15, 2, 1));
    catalogo.adicionarHeroi(Heroi("Cronos", ClasseHeroi::Tita, 35, 5, 2, 2));
    catalogo.adicionarHeroi(Heroi("Oceano", ClasseHeroi::Tita, 35, 5, 2, 2));
    catalogo.adicionarHeroi(Heroi("Hiperião", ClasseHeroi::Tita, 35, 5, 2, 2));
}

Carta* copiaDoCatalogo(const Catalogo& catalogo, const std::string& id)
{
    for (int i = 0; i < catalogo.quantidadeModelos(); i++) {
        if (catalogo.modeloEm(i)->getId() == id) {
            return catalogo.modeloEm(i)->clonar();
        }
    }
    return nullptr;
}

// ------------------- AUXILIARES DOS TESTES --- //

Criatura* novaCriatura(const std::string& nome, int ataque, int vida, bool provocar, bool investida,
                       bool protecao)
{
    return new Criatura("TESTE", nome, 1, ClasseCarta::Neutra, "", CategoriaCriatura::Lacaio,
                        Atributos(ataque, vida), provocar, investida, protecao);
}

/* receberCarta() coloca no fim do deck; dali a carta vai para a mao */
Carta* colocarNaMao(Jogador& jogador, Carta* carta)
{
    jogador.receberCarta(carta);
    jogador.getDeck().remover(jogador.getDeck().quantidade() - 1);
    jogador.getMao().adicionar(carta);
    return carta;
}

Criatura* colocarNaMesa(Jogador& jogador, Criatura* criatura, bool pronta)
{
    jogador.receberCarta(criatura);
    jogador.getDeck().remover(jogador.getDeck().quantidade() - 1);
    jogador.getMesa().adicionar(criatura);
    if (pronta) {
        criatura->novoTurno();
    }
    return criatura;
}
