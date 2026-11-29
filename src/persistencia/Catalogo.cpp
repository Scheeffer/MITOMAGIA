#include "Catalogo.h"

#include "Campos.h"

#include "modelo/Carta.h"
#include "modelo/Criatura.h"
#include "modelo/Feitico.h"
#include "modelo/GeradorAleatorio.h"
#include "modelo/Jogador.h"

// ------------------- CONSTANTES --- //

// Colunas de cartas.txt (a frase e opcional)
const int COLUNA_ID = 0;
const int COLUNA_NOME = 1;
const int COLUNA_TIPO = 2;
const int COLUNA_CATEGORIA = 3;
const int COLUNA_CLASSE = 4;
const int COLUNA_CUSTO = 5;
const int COLUNA_ATAQUE = 6;
const int COLUNA_VIDA = 7;
const int COLUNA_PALAVRAS_CHAVE = 8;
const int COLUNA_EFEITOS = 9;
const int COLUNA_FRASE = 10;
const int COLUNAS_CARTA_MINIMO = 10;
const int COLUNAS_CARTA_MAXIMO = 11;

// Linhas de herois.txt: CLASSE;classe;vida;escudo;danoPoder;custoPoder e PERSONAGEM;nome;classe
const char* const MARCA_CLASSE = "CLASSE";
const char* const MARCA_PERSONAGEM = "PERSONAGEM";
const int COLUNA_MARCA = 0;
const int COLUNA_CLASSE_NOME = 1;
const int COLUNA_CLASSE_VIDA = 2;
const int COLUNA_CLASSE_ESCUDO = 3;
const int COLUNA_CLASSE_DANO_PODER = 4;
const int COLUNA_CLASSE_CUSTO_PODER = 5;
const int COLUNAS_CLASSE = 6;
const int COLUNA_PERSONAGEM_NOME = 1;
const int COLUNA_PERSONAGEM_CLASSE = 2;
const int COLUNAS_PERSONAGEM = 3;
const int VIDA_MINIMA = 1;

// Partes de um efeito: Gatilho:Tipo:valor:Alvo[:duracao]; no Buff o valor e ataque/vida
const int PARTE_GATILHO = 0;
const int PARTE_TIPO = 1;
const int PARTE_VALOR = 2;
const int PARTE_ALVO = 3;
const int PARTE_DURACAO = 4;
const int PARTES_EFEITO_MINIMO = 4;
const int PARTES_EFEITO_MAXIMO = 5;
const char SEPARADOR_BUFF = '/';
const int BUFF_ATAQUE = 0;
const int BUFF_VIDA = 1;
const int PARTES_BUFF = 2;

// Faixas aceitas nos arquivos
const int CUSTO_MAXIMO = 10;

// Caminho previsto da arte (dentro de recursos/arte/)
const char* const PASTA_ARTE_CARTAS = "cartas/";
const char* const EXTENSAO_ARTE = ".png";

// ------------------- CICLO DE VIDA --- //

Catalogo::Catalogo()
{
}

Catalogo::~Catalogo()
{
    for (int i = 0; i < quantidadeModelos(); i++) {
        delete modelos[i];
    }
}

// ------------------- LEITURA DOS ARQUIVOS --- //

/* Le os dois arquivos mesmo que o primeiro falhe, para avisar todos os problemas */
bool Catalogo::carregar(const std::string& arquivoCartas, const std::string& arquivoHerois)
{
    bool cartasLidas = carregarCartas(arquivoCartas);
    bool heroisLidos = carregarHerois(arquivoHerois);
    return cartasLidas && heroisLidos;
}

// ------------------- PREENCHIMENTO --- //

void Catalogo::adicionarModelo(Carta* modelo)
{
    if (modelo != nullptr) {
        modelos.push_back(modelo);
    }
}

void Catalogo::adicionarHeroi(const Heroi& heroi)
{
    herois.push_back(heroi);
}

// ------------------- USO NA PARTIDA --- //

/* clonar() devolve uma carta nova (new); receberCarta() passa a posse ao jogador */
void Catalogo::montarDeck(Jogador& jogador, ClasseHeroi classe) const
{
    ClasseCarta classeDoDeck = classeDasCartas(classe);
    int neutras = 0;
    int daClasse = 0;
    for (int i = 0; i < quantidadeModelos(); i++) {
        const Carta* modelo = modelos[i];
        if (modelo->getClasse() == ClasseCarta::Neutra && neutras < CARTAS_NEUTRAS_POR_DECK) {
            jogador.receberCarta(modelo->clonar());
            neutras++;
        } else if (modelo->getClasse() == classeDoDeck && daClasse < CARTAS_DA_CLASSE_POR_DECK) {
            jogador.receberCarta(modelo->clonar());
            daClasse++;
        }
    }
}

Heroi Catalogo::heroiPorNome(const std::string& personagem) const
{
    for (int i = 0; i < quantidadeHerois(); i++) {
        if (herois[i].getPersonagem() == personagem) {
            return herois[i];
        }
    }
    if (herois.empty()) {
        return heroiVazio();
    }
    return herois[0];
}

Heroi Catalogo::heroiAleatorio(GeradorAleatorio& gerador) const
{
    if (herois.empty()) {
        return heroiVazio();
    }
    return herois[gerador.inteiro(0, quantidadeHerois() - 1)];
}

// ------------------- CONSULTA --- //

int Catalogo::quantidadeModelos() const
{
    return static_cast<int>(modelos.size());
}

const Carta* Catalogo::modeloEm(int indice) const
{
    if (indice < 0 || indice >= quantidadeModelos()) {
        return nullptr;
    }
    return modelos[indice];
}

int Catalogo::quantidadeHerois() const
{
    return static_cast<int>(herois.size());
}

/* Chamar so com indice valido (0 a quantidadeHerois() - 1) */
const Heroi& Catalogo::heroiEm(int indice) const
{
    return herois[indice];
}

// ------------------- AUXILIARES --- //

ClasseCarta Catalogo::classeDasCartas(ClasseHeroi classe) const
{
    switch (classe) {
    case ClasseHeroi::Deus:
        return ClasseCarta::Deus;
    case ClasseHeroi::Semideus:
        return ClasseCarta::Semideus;
    case ClasseHeroi::Tita:
        return ClasseCarta::Tita;
    }
    return ClasseCarta::Neutra;
}

Heroi Catalogo::heroiVazio() const
{
    return Heroi("", ClasseHeroi::Deus, 0, 0, 0, 0);
}

// ------------------- LEITURA DAS CARTAS --- //

bool Catalogo::carregarCartas(const std::string& arquivo)
{
    std::vector<std::string> linhas;
    if (!lerLinhasDoArquivo(arquivo, linhas)) {
        return false;
    }
    for (int i = 0; i < static_cast<int>(linhas.size()); i++) {
        if (linhaIgnoravel(linhas[i])) {
            continue;
        }
        std::string motivo;
        Carta* carta = lerCarta(separarCampos(linhas[i], SEPARADOR_CAMPOS), motivo);
        if (carta == nullptr) {
            avisarLinhaIgnorada(arquivo, i + 1, motivo);
        } else {
            adicionarModelo(carta);
        }
    }
    return true;
}

/* Valida tudo antes do new: se a linha for invalida, nenhuma carta e criada */
Carta* Catalogo::lerCarta(const std::vector<std::string>& campos, std::string& motivo) const
{
    int colunas = static_cast<int>(campos.size());
    if (colunas < COLUNAS_CARTA_MINIMO || colunas > COLUNAS_CARTA_MAXIMO) {
        motivo = "esperadas " + std::to_string(COLUNAS_CARTA_MINIMO) + " ou "
                 + std::to_string(COLUNAS_CARTA_MAXIMO) + " colunas, encontradas " + std::to_string(colunas);
        return nullptr;
    }

    const std::string& id = campos[COLUNA_ID];
    const std::string& nome = campos[COLUNA_NOME];
    if (id.empty() || nome.empty()) {
        motivo = "id e nome sao obrigatorios";
        return nullptr;
    }
    if (existeModelo(id)) {
        motivo = "id repetido: " + id;
        return nullptr;
    }

    TipoCarta tipo = TipoCarta::Criatura;
    ClasseCarta classe = ClasseCarta::Neutra;
    int custo = 0;
    if (!deTexto(campos[COLUNA_TIPO], tipo)) {
        motivo = "tipo invalido: " + campos[COLUNA_TIPO];
        return nullptr;
    }
    if (!deTexto(campos[COLUNA_CLASSE], classe)) {
        motivo = "classe invalida: " + campos[COLUNA_CLASSE];
        return nullptr;
    }
    if (!lerInteiro(campos[COLUNA_CUSTO], custo) || custo < 0 || custo > CUSTO_MAXIMO) {
        motivo = "custo invalido: " + campos[COLUNA_CUSTO];
        return nullptr;
    }

    std::vector<Efeito> efeitos;
    if (!lerEfeitos(campos[COLUNA_EFEITOS], tipo, efeitos, motivo)) {
        return nullptr;
    }

    std::string arte = PASTA_ARTE_CARTAS + id + EXTENSAO_ARTE;
    Carta* carta = nullptr;
    if (tipo == TipoCarta::Criatura) {
        CategoriaCriatura categoria = CategoriaCriatura::Lacaio;
        int ataque = 0;
        int vida = 0;
        bool provocar = false;
        bool investida = false;
        bool protecao = false;
        if (!deTexto(campos[COLUNA_CATEGORIA], categoria)) {
            motivo = "categoria invalida: " + campos[COLUNA_CATEGORIA];
            return nullptr;
        }
        if (!lerInteiro(campos[COLUNA_ATAQUE], ataque) || ataque < 0) {
            motivo = "ataque invalido: " + campos[COLUNA_ATAQUE];
            return nullptr;
        }
        if (!lerInteiro(campos[COLUNA_VIDA], vida) || vida < VIDA_MINIMA) {
            motivo = "vida invalida: " + campos[COLUNA_VIDA];
            return nullptr;
        }
        if (!lerPalavrasChave(campos[COLUNA_PALAVRAS_CHAVE], provocar, investida, protecao, motivo)) {
            return nullptr;
        }
        carta = new Criatura(id, nome, custo, classe, arte, categoria, Atributos(ataque, vida),
                             provocar, investida, protecao);
    } else {
        carta = new Feitico(id, nome, custo, classe, arte);
    }

    for (int i = 0; i < static_cast<int>(efeitos.size()); i++) {
        carta->adicionarEfeito(efeitos[i]);
    }
    if (colunas > COLUNA_FRASE && campos[COLUNA_FRASE] != CAMPO_VAZIO) {
        carta->setFrase(campos[COLUNA_FRASE]);
    }
    return carta;
}

bool Catalogo::lerPalavrasChave(const std::string& campo, bool& provocar, bool& investida, bool& protecao,
                                std::string& motivo) const
{
    if (campo == CAMPO_VAZIO || campo.empty()) {
        return true;
    }
    std::vector<std::string> palavras = separarCampos(campo, SEPARADOR_LISTA);
    for (int i = 0; i < static_cast<int>(palavras.size()); i++) {
        if (palavras[i] == "Provocar") {
            provocar = true;
        } else if (palavras[i] == "Investida") {
            investida = true;
        } else if (palavras[i] == "Protecao") {
            protecao = true;
        } else {
            motivo = "palavra-chave invalida: " + palavras[i];
            return false;
        }
    }
    return true;
}

bool Catalogo::lerEfeitos(const std::string& campo, TipoCarta tipo, std::vector<Efeito>& efeitos,
                          std::string& motivo) const
{
    if (campo == CAMPO_VAZIO || campo.empty()) {
        return true;
    }
    std::vector<std::string> textos = separarCampos(campo, SEPARADOR_EFEITOS);
    for (int i = 0; i < static_cast<int>(textos.size()); i++) {
        if (!lerEfeito(textos[i], tipo, efeitos, motivo)) {
            return false;
        }
    }
    return true;
}

/* Feitico so tem AoJogar, criatura nunca tem AoJogar e EnquantoNaMesa so mexe na renda */
bool Catalogo::lerEfeito(const std::string& texto, TipoCarta tipo, std::vector<Efeito>& efeitos,
                         std::string& motivo) const
{
    std::vector<std::string> partes = separarCampos(texto, SEPARADOR_PARTES_EFEITO);
    int quantidade = static_cast<int>(partes.size());
    if (quantidade < PARTES_EFEITO_MINIMO || quantidade > PARTES_EFEITO_MAXIMO) {
        motivo = "efeito mal formado: " + texto;
        return false;
    }

    Gatilho gatilho = Gatilho::AoJogar;
    TipoEfeito tipoEfeito = TipoEfeito::Dano;
    TipoAlvo alvo = TipoAlvo::Nenhum;
    int duracao = 0;
    if (!deTexto(partes[PARTE_GATILHO], gatilho) || !deTexto(partes[PARTE_TIPO], tipoEfeito)
        || !deTexto(partes[PARTE_ALVO], alvo)) {
        motivo = "gatilho, tipo ou alvo invalido no efeito: " + texto;
        return false;
    }
    if (quantidade == PARTES_EFEITO_MAXIMO && (!lerInteiro(partes[PARTE_DURACAO], duracao) || duracao < 0)) {
        motivo = "duracao invalida no efeito: " + texto;
        return false;
    }

    bool ehFeitico = tipo == TipoCarta::Feitico;
    if (ehFeitico != (gatilho == Gatilho::AoJogar)) {
        motivo = "gatilho " + partes[PARTE_GATILHO] + " nao combina com " + paraTexto(tipo);
        return false;
    }
    bool mexeNaRenda = tipoEfeito == TipoEfeito::AumentarRenda || tipoEfeito == TipoEfeito::ReduzirRenda;
    if (gatilho == Gatilho::EnquantoNaMesa && !mexeNaRenda) {
        motivo = "EnquantoNaMesa so vale para efeitos de renda: " + texto;
        return false;
    }

    if (tipoEfeito == TipoEfeito::Buff) {
        std::vector<std::string> bonus = separarCampos(partes[PARTE_VALOR], SEPARADOR_BUFF);
        int ataque = 0;
        int vida = 0;
        if (static_cast<int>(bonus.size()) != PARTES_BUFF || !lerInteiro(bonus[BUFF_ATAQUE], ataque)
            || !lerInteiro(bonus[BUFF_VIDA], vida)) {
            motivo = "bonus do Buff deve ser ataque/vida: " + texto;
            return false;
        }
        efeitos.push_back(Efeito(Atributos(ataque, vida), gatilho, alvo));
        return true;
    }

    int valor = 0;
    if (!lerInteiro(partes[PARTE_VALOR], valor) || valor < 0) {
        motivo = "valor invalido no efeito: " + texto;
        return false;
    }
    efeitos.push_back(Efeito(tipoEfeito, valor, gatilho, alvo, duracao));
    return true;
}

// ------------------- LEITURA DOS HEROIS --- //

/* Duas passadas (classes, depois personagens): a ordem das linhas no arquivo nao importa */
bool Catalogo::carregarHerois(const std::string& arquivo)
{
    std::vector<std::string> linhas;
    if (!lerLinhasDoArquivo(arquivo, linhas)) {
        return false;
    }

    std::vector<Heroi> classes;
    for (int i = 0; i < static_cast<int>(linhas.size()); i++) {
        if (linhaIgnoravel(linhas[i])) {
            continue;
        }
        std::vector<std::string> campos = separarCampos(linhas[i], SEPARADOR_CAMPOS);
        std::string motivo;
        if (campos[COLUNA_MARCA] == MARCA_CLASSE) {
            if (!lerClasse(campos, classes, motivo)) {
                avisarLinhaIgnorada(arquivo, i + 1, motivo);
            }
        } else if (campos[COLUNA_MARCA] != MARCA_PERSONAGEM) {
            avisarLinhaIgnorada(arquivo, i + 1, "a linha deve comecar com CLASSE ou PERSONAGEM");
        }
    }

    for (int i = 0; i < static_cast<int>(linhas.size()); i++) {
        if (linhaIgnoravel(linhas[i])) {
            continue;
        }
        std::vector<std::string> campos = separarCampos(linhas[i], SEPARADOR_CAMPOS);
        std::string motivo;
        if (campos[COLUNA_MARCA] == MARCA_PERSONAGEM && !lerPersonagem(campos, classes, motivo)) {
            avisarLinhaIgnorada(arquivo, i + 1, motivo);
        }
    }
    return true;
}

/* A classe e guardada como um Heroi "modelo": o personagem e o nome da classe */
bool Catalogo::lerClasse(const std::vector<std::string>& campos, std::vector<Heroi>& classes,
                         std::string& motivo) const
{
    if (static_cast<int>(campos.size()) != COLUNAS_CLASSE) {
        motivo = "CLASSE espera " + std::to_string(COLUNAS_CLASSE) + " colunas";
        return false;
    }
    ClasseHeroi classe = ClasseHeroi::Deus;
    int vida = 0;
    int escudo = 0;
    int danoPoder = 0;
    int custoPoder = 0;
    if (!deTexto(campos[COLUNA_CLASSE_NOME], classe)) {
        motivo = "classe invalida: " + campos[COLUNA_CLASSE_NOME];
        return false;
    }
    if (!lerInteiro(campos[COLUNA_CLASSE_VIDA], vida) || vida < VIDA_MINIMA
        || !lerInteiro(campos[COLUNA_CLASSE_ESCUDO], escudo) || escudo < 0
        || !lerInteiro(campos[COLUNA_CLASSE_DANO_PODER], danoPoder) || danoPoder < 0
        || !lerInteiro(campos[COLUNA_CLASSE_CUSTO_PODER], custoPoder) || custoPoder < 0) {
        motivo = "numeros invalidos na classe " + campos[COLUNA_CLASSE_NOME];
        return false;
    }
    for (int i = 0; i < static_cast<int>(classes.size()); i++) {
        if (classes[i].getClasse() == classe) {
            motivo = "classe repetida: " + campos[COLUNA_CLASSE_NOME];
            return false;
        }
    }
    classes.push_back(Heroi(campos[COLUNA_CLASSE_NOME], classe, vida, escudo, danoPoder, custoPoder));
    return true;
}

bool Catalogo::lerPersonagem(const std::vector<std::string>& campos, const std::vector<Heroi>& classes,
                             std::string& motivo)
{
    if (static_cast<int>(campos.size()) != COLUNAS_PERSONAGEM || campos[COLUNA_PERSONAGEM_NOME].empty()) {
        motivo = "PERSONAGEM espera " + std::to_string(COLUNAS_PERSONAGEM) + " colunas: PERSONAGEM;nome;classe";
        return false;
    }
    if (existeHeroi(campos[COLUNA_PERSONAGEM_NOME])) {
        motivo = "personagem repetido: " + campos[COLUNA_PERSONAGEM_NOME];
        return false;
    }
    ClasseHeroi classe = ClasseHeroi::Deus;
    if (!deTexto(campos[COLUNA_PERSONAGEM_CLASSE], classe)) {
        motivo = "classe invalida: " + campos[COLUNA_PERSONAGEM_CLASSE];
        return false;
    }
    for (int i = 0; i < static_cast<int>(classes.size()); i++) {
        const Heroi& modelo = classes[i];
        if (modelo.getClasse() == classe) {
            adicionarHeroi(Heroi(campos[COLUNA_PERSONAGEM_NOME], classe, modelo.getVidaMaxima(),
                                 modelo.getEscudo(), modelo.getDanoPoder(), modelo.getCustoPoder()));
            return true;
        }
    }
    motivo = "classe " + campos[COLUNA_PERSONAGEM_CLASSE] + " nao foi definida em uma linha CLASSE";
    return false;
}

bool Catalogo::existeModelo(const std::string& id) const
{
    for (int i = 0; i < quantidadeModelos(); i++) {
        if (modelos[i]->getId() == id) {
            return true;
        }
    }
    return false;
}

bool Catalogo::existeHeroi(const std::string& personagem) const
{
    for (int i = 0; i < quantidadeHerois(); i++) {
        if (herois[i].getPersonagem() == personagem) {
            return true;
        }
    }
    return false;
}
