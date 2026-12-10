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

// ------------------- CATALOGO DA V1.2 (40 CARTAS) --- //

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

    Criatura* satiro = criaturaDoCatalogo("N6", "Sátiro Flautista Desafinado", ClasseCarta::Neutra, LACAIO,
                                          1, 1, 1, false, false, false);
    satiro->adicionarEfeito(Efeito(TipoEfeito::Dano, 1, Gatilho::AoEntrarEmCampo, TipoAlvo::Escolhido));
    satiro->setFrase("ninguém pediu bis");
    catalogo.adicionarModelo(satiro);

    Feitico* flecha = feiticoDoCatalogo("N7", "Flecha no Calcanhar", ClasseCarta::Neutra, 1);
    flecha->adicionarEfeito(Efeito(TipoEfeito::Dano, 2, Gatilho::AoJogar, TipoAlvo::CriaturaEscolhida));
    catalogo.adicionarModelo(flecha);

    Criatura* harpia = criaturaDoCatalogo("N8", "Harpia Trombadinha", ClasseCarta::Neutra, MONSTRO,
                                          3, 3, 3, false, false, false);
    harpia->adicionarEfeito(Efeito(TipoEfeito::RoubarDracmas, 1, Gatilho::AoEntrarEmCampo, TipoAlvo::HeroiInimigo));
    catalogo.adicionarModelo(harpia);

    Criatura* grifo = criaturaDoCatalogo("N9", "Grifo do Correio Olímpico", ClasseCarta::Neutra, MONSTRO,
                                         4, 3, 3, false, false, false);
    grifo->adicionarEfeito(Efeito(TipoEfeito::ComprarCarta, 1, Gatilho::AoEntrarEmCampo, TipoAlvo::Nenhum));
    grifo->setFrase("entrega no prazo dos deuses");
    catalogo.adicionarModelo(grifo);

    Criatura* minotauro = criaturaDoCatalogo("N10", "Minotauro Perdido", ClasseCarta::Neutra, MONSTRO,
                                             5, 6, 4, false, false, false);
    minotauro->setFrase("procura a saída do labirinto desde sempre");
    catalogo.adicionarModelo(minotauro);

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

    Criatura* ganimedes = criaturaDoCatalogo("D6", "Ganimedes, o Copeiro", ClasseCarta::Deus, LACAIO,
                                             2, 1, 3, false, false, false);
    ganimedes->adicionarEfeito(Efeito(TipoEfeito::Cura, 2, Gatilho::AoEntrarEmCampo, TipoAlvo::Escolhido));
    ganimedes->setFrase("serve néctar até a quem não pediu");
    catalogo.adicionarModelo(ganimedes);

    Criatura* coruja = criaturaDoCatalogo("D7", "Coruja de Atena, Fiscal de Prova", ClasseCarta::Deus, LACAIO,
                                          3, 2, 4, false, false, false);
    coruja->adicionarEfeito(Efeito(TipoEfeito::ComprarCarta, 1, Gatilho::AoEntrarEmCampo, TipoAlvo::Nenhum));
    catalogo.adicionarModelo(coruja);

    Criatura* aguia = criaturaDoCatalogo("D8", "Águia Fofoqueira do Olimpo", ClasseCarta::Deus, MONSTRO,
                                         4, 5, 3, false, false, false);
    aguia->adicionarEfeito(Efeito(TipoEfeito::Dano, 2, Gatilho::AoEntrarEmCampo, TipoAlvo::HeroiInimigo));
    aguia->setFrase("conta tudo para o chefe");
    catalogo.adicionarModelo(aguia);

    Feitico* ira = feiticoDoCatalogo("D9", "Ira Divina Parcelada", ClasseCarta::Deus, 4);
    ira->adicionarEfeito(Efeito(TipoEfeito::Dano, 3, Gatilho::AoJogar, TipoAlvo::Escolhido));
    ira->adicionarEfeito(Efeito(TipoEfeito::Dano, 2, Gatilho::AoJogar, TipoAlvo::HeroiInimigo));
    catalogo.adicionarModelo(ira);

    Criatura* fenix = criaturaDoCatalogo("D10", "Fênix com Seguro de Vida", ClasseCarta::Deus, MONSTRO,
                                         6, 5, 6, false, false, false);
    fenix->adicionarEfeito(Efeito(TipoEfeito::Cura, 6, Gatilho::AoMorrer, TipoAlvo::ProprioHeroi));
    catalogo.adicionarModelo(fenix);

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

    Criatura* icaro = criaturaDoCatalogo("S6", "Ícaro, Piloto Estagiário", ClasseCarta::Semideus, LACAIO,
                                         2, 3, 1, false, true, false);
    icaro->setFrase("a cera é da mais barata");
    catalogo.adicionarModelo(icaro);

    Feitico* sandalias = feiticoDoCatalogo("S7", "Sandálias Aladas de Segunda Mão", ClasseCarta::Semideus, 2);
    sandalias->adicionarEfeito(Efeito(Atributos(1, 0), Gatilho::AoJogar, TipoAlvo::CriaturaAliada));
    sandalias->adicionarEfeito(Efeito(TipoEfeito::ComprarCarta, 1, Gatilho::AoJogar, TipoAlvo::Nenhum));
    catalogo.adicionarModelo(sandalias);

    Criatura* atalanta = criaturaDoCatalogo("S8", "Atalanta, Treinadora de Corrida", ClasseCarta::Semideus, LACAIO,
                                            3, 2, 1, false, true, false);
    atalanta->adicionarEfeito(Efeito(Atributos(1, 1), Gatilho::AoEntrarEmCampo, TipoAlvo::CriaturaAliada));
    catalogo.adicionarModelo(atalanta);

    Criatura* teseu = criaturaDoCatalogo("S9", "Teseu e o Novelo Embolado", ClasseCarta::Semideus, LACAIO,
                                         4, 2, 3, false, false, true);
    teseu->adicionarEfeito(Efeito(TipoEfeito::ComprarCarta, 1, Gatilho::AoEntrarEmCampo, TipoAlvo::Nenhum));
    catalogo.adicionarModelo(teseu);

    Criatura* cavalo = criaturaDoCatalogo("S10", "Cavalo de Troia (Presente!)", ClasseCarta::Semideus, MONSTRO,
                                          6, 3, 5, false, false, false);
    cavalo->adicionarEfeito(Efeito(TipoEfeito::Dano, 3, Gatilho::AoMorrer, TipoAlvo::HeroiInimigo));
    cavalo->setFrase("tem gente aí dentro");
    catalogo.adicionarModelo(cavalo);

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

    Criatura* gigante = criaturaDoCatalogo("T6", "Gigante de Pedra Sonolento", ClasseCarta::Tita, MONSTRO,
                                           4, 2, 6, true, false, false);
    gigante->setFrase("dorme em serviço, mas dorme na frente");
    catalogo.adicionarModelo(gigante);

    Feitico* amnesia = feiticoDoCatalogo("T7", "Amnésia de Mnemósine", ClasseCarta::Tita, 3);
    amnesia->adicionarEfeito(Efeito(TipoEfeito::ReduzirRenda, 1, Gatilho::AoJogar, TipoAlvo::HeroiInimigo, 2));
    amnesia->adicionarEfeito(Efeito(TipoEfeito::ComprarCarta, 1, Gatilho::AoJogar, TipoAlvo::Nenhum));
    catalogo.adicionarModelo(amnesia);

    Criatura* atlas = criaturaDoCatalogo("T8", "Atlas, o Carregador Sênior", ClasseCarta::Tita, MONSTRO,
                                         5, 3, 6, true, false, false);
    atlas->setFrase("foi ele quem treinou o Júnior");
    catalogo.adicionarModelo(atlas);

    Criatura* cobrador = criaturaDoCatalogo("T9", "Cobrador de Pedágio do Tártaro", ClasseCarta::Tita, LACAIO,
                                            3, 2, 3, false, false, false);
    cobrador->adicionarEfeito(Efeito(TipoEfeito::ReduzirRenda, 1, Gatilho::EnquantoNaMesa, TipoAlvo::HeroiInimigo));
    catalogo.adicionarModelo(cobrador);

    Feitico* colo = feiticoDoCatalogo("T10", "Colo de Gaia", ClasseCarta::Tita, 3);
    colo->adicionarEfeito(Efeito(Atributos(0, 3), Gatilho::AoJogar, TipoAlvo::CriaturaAliada));
    colo->adicionarEfeito(Efeito(TipoEfeito::Cura, 3, Gatilho::AoJogar, TipoAlvo::ProprioHeroi));
    catalogo.adicionarModelo(colo);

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
