#include "Enumeracoes.h"

// ------------------- CONVERSAO PARA TEXTO --- //
// Um switch por enumeracao: o compilador avisa (-Wswitch) se faltar um valor.

std::string paraTexto(ClasseHeroi valor)
{
    switch (valor) {
    case ClasseHeroi::Deus:     return "Deus";
    case ClasseHeroi::Semideus: return "Semideus";
    case ClasseHeroi::Tita:     return "Tita";
    }
    return "";
}

std::string paraTexto(ClasseCarta valor)
{
    switch (valor) {
    case ClasseCarta::Neutra:   return "Neutra";
    case ClasseCarta::Deus:     return "Deus";
    case ClasseCarta::Semideus: return "Semideus";
    case ClasseCarta::Tita:     return "Tita";
    }
    return "";
}

std::string paraTexto(TipoCarta valor)
{
    switch (valor) {
    case TipoCarta::Criatura: return "Criatura";
    case TipoCarta::Feitico:  return "Feitico";
    }
    return "";
}

std::string paraTexto(CategoriaCriatura valor)
{
    switch (valor) {
    case CategoriaCriatura::Monstro: return "Monstro";
    case CategoriaCriatura::Lacaio:  return "Lacaio";
    }
    return "";
}

std::string paraTexto(TipoEfeito valor)
{
    switch (valor) {
    case TipoEfeito::Dano:          return "Dano";
    case TipoEfeito::Cura:          return "Cura";
    case TipoEfeito::ComprarCarta:  return "ComprarCarta";
    case TipoEfeito::GanharDracmas: return "GanharDracmas";
    case TipoEfeito::Buff:          return "Buff";
    case TipoEfeito::AumentarRenda: return "AumentarRenda";
    case TipoEfeito::RoubarDracmas: return "RoubarDracmas";
    case TipoEfeito::ReduzirRenda:  return "ReduzirRenda";
    }
    return "";
}

std::string paraTexto(Gatilho valor)
{
    switch (valor) {
    case Gatilho::AoJogar:         return "AoJogar";
    case Gatilho::AoEntrarEmCampo: return "AoEntrarEmCampo";
    case Gatilho::AoMorrer:        return "AoMorrer";
    case Gatilho::EnquantoNaMesa:  return "EnquantoNaMesa";
    }
    return "";
}

std::string paraTexto(TipoAlvo valor)
{
    switch (valor) {
    case TipoAlvo::Escolhido:         return "Escolhido";
    case TipoAlvo::CriaturaEscolhida: return "CriaturaEscolhida";
    case TipoAlvo::CriaturaAliada:    return "CriaturaAliada";
    case TipoAlvo::ProprioHeroi:      return "ProprioHeroi";
    case TipoAlvo::HeroiInimigo:      return "HeroiInimigo";
    case TipoAlvo::Nenhum:            return "Nenhum";
    }
    return "";
}

std::string paraTexto(ResultadoPartida valor)
{
    switch (valor) {
    case ResultadoPartida::EmAndamento: return "EmAndamento";
    case ResultadoPartida::Vitoria:     return "Vitoria";
    case ResultadoPartida::Derrota:     return "Derrota";
    }
    return "";
}

std::string paraTexto(TipoEventoBatalha valor)
{
    switch (valor) {
    case TipoEventoBatalha::DanoVida:        return "DanoVida";
    case TipoEventoBatalha::DanoEscudo:      return "DanoEscudo";
    case TipoEventoBatalha::Cura:            return "Cura";
    case TipoEventoBatalha::Bonus:           return "Bonus";
    case TipoEventoBatalha::ProtecaoPerdida: return "ProtecaoPerdida";
    }
    return "";
}

// ------------------- CONVERSAO DE TEXTO --- //
// Compara com paraTexto() de cada valor: o texto de cada valor fica escrito
// num lugar so, e ida e volta sempre concordam.

bool deTexto(const std::string& texto, ClasseHeroi& saida)
{
    if (texto == paraTexto(ClasseHeroi::Deus))     { saida = ClasseHeroi::Deus;     return true; }
    if (texto == paraTexto(ClasseHeroi::Semideus)) { saida = ClasseHeroi::Semideus; return true; }
    if (texto == paraTexto(ClasseHeroi::Tita))     { saida = ClasseHeroi::Tita;     return true; }
    return false;
}

bool deTexto(const std::string& texto, ClasseCarta& saida)
{
    if (texto == paraTexto(ClasseCarta::Neutra))   { saida = ClasseCarta::Neutra;   return true; }
    if (texto == paraTexto(ClasseCarta::Deus))     { saida = ClasseCarta::Deus;     return true; }
    if (texto == paraTexto(ClasseCarta::Semideus)) { saida = ClasseCarta::Semideus; return true; }
    if (texto == paraTexto(ClasseCarta::Tita))     { saida = ClasseCarta::Tita;     return true; }
    return false;
}

bool deTexto(const std::string& texto, TipoCarta& saida)
{
    if (texto == paraTexto(TipoCarta::Criatura)) { saida = TipoCarta::Criatura; return true; }
    if (texto == paraTexto(TipoCarta::Feitico))  { saida = TipoCarta::Feitico;  return true; }
    return false;
}

bool deTexto(const std::string& texto, CategoriaCriatura& saida)
{
    if (texto == paraTexto(CategoriaCriatura::Monstro)) { saida = CategoriaCriatura::Monstro; return true; }
    if (texto == paraTexto(CategoriaCriatura::Lacaio))  { saida = CategoriaCriatura::Lacaio;  return true; }
    return false;
}

bool deTexto(const std::string& texto, TipoEfeito& saida)
{
    if (texto == paraTexto(TipoEfeito::Dano))          { saida = TipoEfeito::Dano;          return true; }
    if (texto == paraTexto(TipoEfeito::Cura))          { saida = TipoEfeito::Cura;          return true; }
    if (texto == paraTexto(TipoEfeito::ComprarCarta))  { saida = TipoEfeito::ComprarCarta;  return true; }
    if (texto == paraTexto(TipoEfeito::GanharDracmas)) { saida = TipoEfeito::GanharDracmas; return true; }
    if (texto == paraTexto(TipoEfeito::Buff))          { saida = TipoEfeito::Buff;          return true; }
    if (texto == paraTexto(TipoEfeito::AumentarRenda)) { saida = TipoEfeito::AumentarRenda; return true; }
    if (texto == paraTexto(TipoEfeito::RoubarDracmas)) { saida = TipoEfeito::RoubarDracmas; return true; }
    if (texto == paraTexto(TipoEfeito::ReduzirRenda))  { saida = TipoEfeito::ReduzirRenda;  return true; }
    return false;
}

bool deTexto(const std::string& texto, Gatilho& saida)
{
    if (texto == paraTexto(Gatilho::AoJogar))         { saida = Gatilho::AoJogar;         return true; }
    if (texto == paraTexto(Gatilho::AoEntrarEmCampo)) { saida = Gatilho::AoEntrarEmCampo; return true; }
    if (texto == paraTexto(Gatilho::AoMorrer))        { saida = Gatilho::AoMorrer;        return true; }
    if (texto == paraTexto(Gatilho::EnquantoNaMesa))  { saida = Gatilho::EnquantoNaMesa;  return true; }
    return false;
}

bool deTexto(const std::string& texto, TipoAlvo& saida)
{
    if (texto == paraTexto(TipoAlvo::Escolhido))         { saida = TipoAlvo::Escolhido;         return true; }
    if (texto == paraTexto(TipoAlvo::CriaturaEscolhida)) { saida = TipoAlvo::CriaturaEscolhida; return true; }
    if (texto == paraTexto(TipoAlvo::CriaturaAliada))    { saida = TipoAlvo::CriaturaAliada;    return true; }
    if (texto == paraTexto(TipoAlvo::ProprioHeroi))      { saida = TipoAlvo::ProprioHeroi;      return true; }
    if (texto == paraTexto(TipoAlvo::HeroiInimigo))      { saida = TipoAlvo::HeroiInimigo;      return true; }
    if (texto == paraTexto(TipoAlvo::Nenhum))            { saida = TipoAlvo::Nenhum;            return true; }
    return false;
}

bool deTexto(const std::string& texto, ResultadoPartida& saida)
{
    if (texto == paraTexto(ResultadoPartida::EmAndamento)) { saida = ResultadoPartida::EmAndamento; return true; }
    if (texto == paraTexto(ResultadoPartida::Vitoria))     { saida = ResultadoPartida::Vitoria;     return true; }
    if (texto == paraTexto(ResultadoPartida::Derrota))     { saida = ResultadoPartida::Derrota;     return true; }
    return false;
}
