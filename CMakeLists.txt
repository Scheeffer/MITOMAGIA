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
    src/modelo/Enumeracoes.h           src/modelo/Enumeracoes.cpp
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
    src/persistencia/Campos.h          src/persistencia/Campos.cpp
    src/persistencia/Catalogo.h        src/persistencia/Catalogo.cpp
    src/persistencia/RegistroPartida.h src/persistencia/RegistroPartida.cpp
    src/persistencia/Historico.h       src/persistencia/Historico.cpp
    src/persistencia/Opcoes.h          src/persistencia/Opcoes.cpp
)

add_library(mitomagia_modelo STATIC ${FONTES_MODELO} ${FONTES_PERSISTENCIA})
target_include_directories(mitomagia_modelo PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(mitomagia_modelo PUBLIC Qt6::Core)
target_compile_options(mitomagia_modelo PRIVATE ${AVISOS_COMPILADOR})

# ------------------- DADOS (cartas.txt, herois.txt) --- #
# Copiados para junto dos executaveis a cada build, para que uma edicao em
# dados/ valha sem recompilar o codigo. historico.txt e opcoes.txt sao
# criados pelo jogo nessa mesma pasta.
add_custom_target(mitomagia_dados ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/dados ${CMAKE_CURRENT_BINARY_DIR}/dados
    COMMENT "Copiando dados/ para junto do executavel"
)

# ------------------- JOGO (INTERFACE QT) --- #
# As telas so leem o estado e chamam os metodos publicos da Partida.
# recursos.qrc embute a arte de recursos/arte/ (AUTORCC); sem imagem, a
# interface desenha um placeholder.
set(FONTES_INTERFACE
    src/interface/Estilo.h             src/interface/Estilo.cpp
    src/interface/WidgetCarta.h        src/interface/WidgetCarta.cpp
    src/interface/TelaMenu.h           src/interface/TelaMenu.cpp
    src/interface/TelaSelecaoHeroi.h   src/interface/TelaSelecaoHeroi.cpp
    src/interface/TelaMulligan.h       src/interface/TelaMulligan.cpp
    src/interface/TelaPartida.h        src/interface/TelaPartida.cpp
    src/interface/TelaResultado.h      src/interface/TelaResultado.cpp
    src/interface/TelaHistorico.h      src/interface/TelaHistorico.cpp
    src/interface/TelaRegras.h         src/interface/TelaRegras.cpp
    src/interface/JanelaPrincipal.h    src/interface/JanelaPrincipal.cpp
    recursos/recursos.qrc
)

add_executable(mitomagia src/main.cpp ${FONTES_INTERFACE})
set_target_properties(mitomagia PROPERTIES AUTOMOC ON AUTORCC ON)
target_link_libraries(mitomagia PRIVATE mitomagia_modelo Qt6::Widgets)
target_compile_options(mitomagia PRIVATE ${AVISOS_COMPILADOR})
add_dependencies(mitomagia mitomagia_dados)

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
    testes/TestesPersistencia.cpp
)

add_executable(mitomagia_testes ${FONTES_TESTES})
target_link_libraries(mitomagia_testes PRIVATE mitomagia_modelo)
target_compile_options(mitomagia_testes PRIVATE ${AVISOS_COMPILADOR})
add_dependencies(mitomagia_testes mitomagia_dados)

# Os testes abrem dados/cartas.txt relativo a pasta do executavel.
enable_testing()
add_test(NAME mitomagia_testes COMMAND mitomagia_testes WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

# ------------------- PACOTE DE RESERVA (APRESENTACAO) --- #
# Fora do build normal: "cmake --build <pasta de build> --target pacote" (no
# Qt Creator: botao direito no alvo pacote -> Compilar). Monta a pasta
# <pasta de build>/MITOMAGIA_pacote, que roda num Windows sem o Qt: o jogo, as
# DLLs do Qt e do compilador (windeployqt do proprio kit), a pasta dados/ e os
# arquivos de pacote/ (LEIAME.txt e o atalho da semente 251). A pasta gerada
# nao entra no git.
set(PASTA_PACOTE ${CMAKE_CURRENT_BINARY_DIR}/MITOMAGIA_pacote)
add_custom_target(pacote
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${PASTA_PACOTE}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${PASTA_PACOTE}
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:mitomagia> ${PASTA_PACOTE}
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/dados ${PASTA_PACOTE}/dados
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/pacote ${PASTA_PACOTE}
    COMMAND $<TARGET_FILE:Qt6::windeployqt> --no-translations --no-system-d3d-compiler --no-opengl-sw
            --compiler-runtime ${PASTA_PACOTE}/mitomagia.exe
    DEPENDS mitomagia
    COMMENT "Montando o pacote de reserva em ${PASTA_PACOTE}"
    VERBATIM
)
