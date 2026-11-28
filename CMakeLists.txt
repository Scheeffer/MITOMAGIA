# ------------------- MITOMAGIA - BUILD --- #
# Tres alvos:
#   mitomagia_modelo  biblioteca estatica com as regras (src/modelo) e a persistencia (src/persistencia)
#   mitomagia         o jogo, com a interface em Qt Widgets
#   mitomagia_testes  testes do modelo no console, sem framework externo

cmake_minimum_required(VERSION 3.16)

project(MITOMAGIA VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# ------------------- AVISOS DO COMPILADOR --- #
# O codigo deve compilar sem nenhum aviso.
if(MSVC)
    set(AVISOS_COMPILADOR /W4)
else()
    set(AVISOS_COMPILADOR -Wall -Wextra)
endif()

# ------------------- BIBLIOTECA DO MODELO --- #
# Modelo e persistencia em C++ puro. A unica dependencia do Qt e o Qt6::Core,
# usado apenas pelo GeradorAleatorio (encapsula o QRandomGenerator).
set(FONTES_MODELO
    src/modelo/Enumeracoes.h
    src/modelo/GeradorAleatorio.h      src/modelo/GeradorAleatorio.cpp
    src/modelo/Atributos.h             src/modelo/Atributos.cpp
    src/modelo/Alvo.h                  src/modelo/Alvo.cpp
    src/modelo/Efeito.h                src/modelo/Efeito.cpp
    src/modelo/Carta.h                 src/modelo/Carta.cpp
    src/modelo/Criatura.h              src/modelo/Criatura.cpp
    src/modelo/Feitico.h               src/modelo/Feitico.cpp
    src/modelo/Heroi.h                 src/modelo/Heroi.cpp
    src/modelo/ModificadorRenda.h      src/modelo/ModificadorRenda.cpp
    src/modelo/Tesouro.h               src/modelo/Tesouro.cpp
    src/modelo/PilhaDeCartas.h         src/modelo/PilhaDeCartas.cpp
    src/modelo/Mesa.h                  src/modelo/Mesa.cpp
    src/modelo/LogPartida.h            src/modelo/LogPartida.cpp
    src/modelo/Jogador.h               src/modelo/Jogador.cpp
    src/modelo/JogadorHumano.h         src/modelo/JogadorHumano.cpp
    src/modelo/JogadorIA.h             src/modelo/JogadorIA.cpp
    src/modelo/Partida.h               src/modelo/Partida.cpp
)

set(FONTES_PERSISTENCIA
    src/persistencia/Catalogo.h        src/persistencia/Catalogo.cpp
)

add_library(mitomagia_modelo STATIC ${FONTES_MODELO} ${FONTES_PERSISTENCIA})
target_include_directories(mitomagia_modelo PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(mitomagia_modelo PUBLIC Qt6::Core)
target_compile_options(mitomagia_modelo PRIVATE ${AVISOS_COMPILADOR})

# ------------------- JOGO (INTERFACE QT) --- #
set(FONTES_INTERFACE
)

add_executable(mitomagia src/main.cpp ${FONTES_INTERFACE})
set_target_properties(mitomagia PROPERTIES AUTOMOC ON AUTORCC ON)
target_link_libraries(mitomagia PRIVATE mitomagia_modelo Qt6::Widgets)
target_compile_options(mitomagia PRIVATE ${AVISOS_COMPILADOR})

# ------------------- TESTES DO MODELO --- #
set(FONTES_TESTES
    testes/main.cpp
    testes/Verificador.h
    testes/Verificador.cpp
    testes/Testes.h
    testes/DadosDeTeste.h
    testes/DadosDeTeste.cpp
    testes/TestesGerador.cpp
    testes/TestesTesouro.cpp
    testes/TestesHeroi.cpp
    testes/TestesCartas.cpp
    testes/TestesZonas.cpp
    testes/TestesPartida.cpp
)

add_executable(mitomagia_testes ${FONTES_TESTES})
target_link_libraries(mitomagia_testes PRIVATE mitomagia_modelo)
target_compile_options(mitomagia_testes PRIVATE ${AVISOS_COMPILADOR})

enable_testing()
add_test(NAME mitomagia_testes COMMAND mitomagia_testes)
