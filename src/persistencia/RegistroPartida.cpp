#include "RegistroPartida.h"

#include "Campos.h"

#include <vector>

// ------------------- CONSTANTES --- //

const int COLUNA_DATA = 0;
const int COLUNA_HEROI_JOGADOR = 1;
const int COLUNA_CLASSE_JOGADOR = 2;
const int COLUNA_HEROI_IA = 3;
const int COLUNA_RESULTADO = 4;
const int COLUNA_TURNOS = 5;
const int COLUNAS_REGISTRO = 6;

// ------------------- CONSTRUTORES (SOBRECARGA) --- //

RegistroPartida::RegistroPartida(const std::string& data, const std::string& heroiJogador,
                                 ClasseHeroi classeJogador, const std::string& heroiIA,
                                 ResultadoPartida resultado, int turnos)
    : data(data),
      heroiJogador(heroiJogador),
      classeJogador(classeJogador),
      heroiIA(heroiIA),
      resultado(resultado),
      turnos(turnos),
      valido(resultado != ResultadoPartida::EmAndamento && turnos >= 0)
{
}

/* Comeca invalido e so fica valido se todos os campos forem lidos */
RegistroPartida::RegistroPartida(const std::string& linha)
    : data(),
      heroiJogador(),
      classeJogador(ClasseHeroi::Deus),
      heroiIA(),
      resultado(ResultadoPartida::EmAndamento),
      turnos(0),
      valido(false)
{
    std::vector<std::string> campos = separarCampos(linha, SEPARADOR_CAMPOS);
    if (static_cast<int>(campos.size()) != COLUNAS_REGISTRO) {
        return;
    }
    if (campos[COLUNA_DATA].empty() || campos[COLUNA_HEROI_JOGADOR].empty() || campos[COLUNA_HEROI_IA].empty()) {
        return;
    }
    if (!deTexto(campos[COLUNA_CLASSE_JOGADOR], classeJogador)
        || !deTexto(campos[COLUNA_RESULTADO], resultado)
        || !lerInteiro(campos[COLUNA_TURNOS], turnos)) {
        return;
    }
    data = campos[COLUNA_DATA];
    heroiJogador = campos[COLUNA_HEROI_JOGADOR];
    heroiIA = campos[COLUNA_HEROI_IA];
    valido = resultado != ResultadoPartida::EmAndamento && turnos >= 0;
}

// ------------------- CONSULTA --- //

bool RegistroPartida::ehValido() const
{
    return valido;
}

const std::string& RegistroPartida::getData() const
{
    return data;
}

const std::string& RegistroPartida::getHeroiJogador() const
{
    return heroiJogador;
}

ClasseHeroi RegistroPartida::getClasseJogador() const
{
    return classeJogador;
}

const std::string& RegistroPartida::getHeroiIA() const
{
    return heroiIA;
}

ResultadoPartida RegistroPartida::getResultado() const
{
    return resultado;
}

int RegistroPartida::getTurnos() const
{
    return turnos;
}

// ------------------- OPERADOR DE SAIDA --- //

std::ostream& operator<<(std::ostream& saida, const RegistroPartida& registro)
{
    saida << registro.getData() << SEPARADOR_CAMPOS
          << registro.getHeroiJogador() << SEPARADOR_CAMPOS
          << paraTexto(registro.getClasseJogador()) << SEPARADOR_CAMPOS
          << registro.getHeroiIA() << SEPARADOR_CAMPOS
          << paraTexto(registro.getResultado()) << SEPARADOR_CAMPOS
          << registro.getTurnos();
    return saida;
}
