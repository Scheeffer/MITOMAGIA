# ------------------- MITOMAGIA - BUILD --- #
# Tres alvos principais:
#   mitomagia_modelo  biblioteca estatica com as regras (src/modelo) e a persistencia (src/persistencia)
#   mitomagia         o jogo (MITOMAGIA.exe), com a interface em Qt Widgets
#   mitomagia_testes  testes do modelo no console, sem framework externo
# Auxiliares: mitomagia_dados (copia dados/), mitomagia_recurso (icone e versao
# do .exe, so no Windows) e pacote (pasta e zip para jogar sem o Qt, fora do build normal).

cmake_minimum_required(VERSION 3.16)

# A versao do jogo tem uma unica fonte: esta linha. O recurso do Windows
# (Propriedades -> Detalhes do MITOMAGIA.exe) e gerado a partir dela.
project(MITOMAGIA VERSION 1.2 LANGUAGES CXX)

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
    src/modelo/EventoBatalha.h         src/modelo/EventoBatalha.cpp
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
# recursos.qrc embute a arte de recursos/arte/, o icone e as fontes de
# recursos/fontes/ (AUTORCC); sem imagem, a interface desenha um placeholder.
set(FONTES_INTERFACE
    src/interface/Estilo.h             src/interface/Estilo.cpp
    src/interface/WidgetCarta.h        src/interface/WidgetCarta.cpp
    src/interface/TelaComFundo.h       src/interface/TelaComFundo.cpp
    src/interface/BalaoDeValor.h       src/interface/BalaoDeValor.cpp
    src/interface/BalaoDeFala.h        src/interface/BalaoDeFala.cpp
    src/interface/RotuloClicavel.h     src/interface/RotuloClicavel.cpp
    src/interface/DialogoManual.h      src/interface/DialogoManual.cpp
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

# O alvo continua "mitomagia"; o arquivo gerado se chama MITOMAGIA.exe.
set_target_properties(mitomagia PROPERTIES OUTPUT_NAME ${PROJECT_NAME})

# ------------------- WINDOWS: ICONE, VERSAO E CONSOLE --- #
if(WIN32)
    # Recurso do Windows (.rc): o icone do arquivo .exe e os dados de versao.
    # O modelo recursos/mitomagia.rc.in recebe o nome e a versao do project();
    # o mitomagia.rc gerado fica na pasta de build e o windres do MinGW o compila.
    # "VERSION 1.2" nao tem o terceiro numero; no Windows ele vira 0 (1.2.0).
    if(PROJECT_VERSION_PATCH STREQUAL "")
        set(VERSAO_CORRECAO 0)
    else()
        set(VERSAO_CORRECAO ${PROJECT_VERSION_PATCH})
    endif()
    set(CAMINHO_ICONE ${CMAKE_CURRENT_SOURCE_DIR}/recursos/icone/mitomagia.ico)
    configure_file(recursos/mitomagia.rc.in ${CMAKE_CURRENT_BINARY_DIR}/mitomagia.rc @ONLY)
    # Compilado num alvo proprio, sem as pastas de include do jogo: o windres
    # repassa essas pastas ao pre-processador e quebra caminhos com espaco
    # (como "Area de Trabalho"). O mitomagia recebe o objeto pronto.
    add_library(mitomagia_recurso OBJECT ${CMAKE_CURRENT_BINARY_DIR}/mitomagia.rc)
    target_link_libraries(mitomagia PRIVATE mitomagia_recurso)

    # Debug: programa de console; fora do Qt Creator, os avisos de linha
    # ignorada em dados/*.txt aparecem no terminal. Outras configuracoes
    # (Release): programa de janela, sem o console preto. Pelo Qt Creator, os
    # avisos aparecem na Saida da aplicacao nos dois casos (dados/FORMATO.md).
    set_target_properties(mitomagia PROPERTIES WIN32_EXECUTABLE $<NOT:$<CONFIG:Debug>>)
endif()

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
    testes/TestesEventos.cpp
    testes/TestesCartasNovas.cpp
    testes/TestesPersistencia.cpp
)

add_executable(mitomagia_testes ${FONTES_TESTES})
target_link_libraries(mitomagia_testes PRIVATE mitomagia_modelo)
target_compile_options(mitomagia_testes PRIVATE ${AVISOS_COMPILADOR})
add_dependencies(mitomagia_testes mitomagia_dados)

# Os testes abrem dados/cartas.txt relativo a pasta do executavel.
enable_testing()
add_test(NAME mitomagia_testes COMMAND mitomagia_testes WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

# ------------------- PACOTE E INSTALACAO --- #
# Fora do build normal: "cmake --build <pasta de build> --target pacote" (no
# Qt Creator, na configuracao Release: botao direito no alvo pacote -> Compilar).
#
# Windows: gera MITOMAGIA_v<versao>/ e MITOMAGIA_v<versao>_windows.zip com as
#   DLLs do Qt e do compilador (windeployqt), dados/, licencas/ e pacote/.
# Linux: gera MITOMAGIA_v<versao>/ e MITOMAGIA_v<versao>_linux.tar.gz (com
#   dados/, licencas/, icone e scripts de pacote_linux/) e, em sistemas com
#   dpkg-deb e dpkg-shlibdeps (pacote dpkg-dev, no Ubuntu, Mint, Zorin e
#   Debian), o pacote mitomagia_<versao>_<arch>.deb.
# Nenhum arquivo gerado entra no git.
set(NOME_PACOTE ${PROJECT_NAME}_v${PROJECT_VERSION})
set(PASTA_PACOTE ${CMAKE_CURRENT_BINARY_DIR}/${NOME_PACOTE})

if(WIN32)
    set(ZIP_PACOTE ${CMAKE_CURRENT_BINARY_DIR}/${NOME_PACOTE}_windows.zip)

    # Partes do Qt que o windeployqt copiaria e o jogo nao usa: rede (com tls,
    # networkinformation e generic, que so existem para ela) e imagens SVG e GIF.
    # O jogo so abre PNG, JPG e ICO.
    set(PARTES_SEM_USO --no-network --no-svg
        --skip-plugin-types tls,networkinformation,generic,iconengines
        --exclude-plugins qsvg,qgif
    )

    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        add_custom_target(pacote
            COMMAND ${CMAKE_COMMAND} -E remove_directory ${PASTA_PACOTE}
            COMMAND ${CMAKE_COMMAND} -E rm -f ${ZIP_PACOTE}
            COMMAND ${CMAKE_COMMAND} -E make_directory ${PASTA_PACOTE}/licencas
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:mitomagia> ${PASTA_PACOTE}
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/dados ${PASTA_PACOTE}/dados
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/pacote ${PASTA_PACOTE}
            COMMAND ${CMAKE_COMMAND} -E copy
                    ${CMAKE_CURRENT_SOURCE_DIR}/recursos/fontes/OFL_Cinzel.txt
                    ${CMAKE_CURRENT_SOURCE_DIR}/recursos/fontes/OFL_Nunito.txt
                    ${PASTA_PACOTE}/licencas
            COMMAND $<TARGET_FILE:Qt6::windeployqt> --release --no-translations --no-system-d3d-compiler
                    --no-system-dxc-compiler --no-opengl-sw ${PARTES_SEM_USO}
                    --compiler-runtime ${PASTA_PACOTE}/$<TARGET_FILE_NAME:mitomagia>
            COMMAND ${CMAKE_COMMAND} -E tar cf ${ZIP_PACOTE} --format=zip ${NOME_PACOTE}
            WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
            DEPENDS mitomagia
            COMMENT "Montando ${PASTA_PACOTE} e o zip"
            VERBATIM
        )
    else()
        # O Debug abre um console e precisa das DLLs de depuracao: nao serve para entregar.
        add_custom_target(pacote
            COMMAND ${CMAKE_COMMAND} -E echo "[pacote] So existe na configuracao Release; esta e a '${CMAKE_BUILD_TYPE}'."
            COMMAND ${CMAKE_COMMAND} -E echo "[pacote] No Qt Creator: troque para Release, rode o CMake e compile o alvo pacote."
            COMMAND ${CMAKE_COMMAND} -E false
            COMMENT "Conferindo a configuracao do pacote"
            VERBATIM
        )
    endif()
elseif(UNIX AND NOT APPLE)
    include(GNUInstallDirs)

    install(TARGETS mitomagia RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
    install(CODE "execute_process(COMMAND \"${CMAKE_COMMAND}\" -E create_symlink MITOMAGIA \"\$ENV{DESTDIR}\${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_BINDIR}/mitomagia\")")
    install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/dados DESTINATION ${CMAKE_INSTALL_DATADIR}/mitomagia)
    install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/recursos/icone/mitomagia.png
            DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps)
    install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/pacote_linux/mitomagia.desktop
            DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
    install(FILES
            ${CMAKE_CURRENT_SOURCE_DIR}/pacote_linux/LEIAME_LINUX.txt
            ${CMAKE_CURRENT_SOURCE_DIR}/recursos/fontes/OFL_Cinzel.txt
            ${CMAKE_CURRENT_SOURCE_DIR}/recursos/fontes/OFL_Nunito.txt
            DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/mitomagia)

    # Configuracao do CPack para gerar o pacote .deb (Ubuntu e derivados)
    set(CPACK_PACKAGE_NAME "mitomagia")
    set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
    set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Jogo de cartas por turnos da mitologia grega")
    set(CPACK_PACKAGE_DESCRIPTION "MITOMAGIA e um jogo de cartas por turnos, ambientado na mitologia grega e com tom comico, em que voce enfrenta o computador.")
    set(CPACK_PACKAGE_CONTACT "Henzo Gabriel Scheeffer <https://github.com/Scheeffer/MITOMAGIA>")
    set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/Scheeffer/MITOMAGIA")
    set(CPACK_DEBIAN_PACKAGE_SECTION "games")
    set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
    set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
    set(CPACK_DEBIAN_PACKAGE_DEPENDS "qt6-qpa-plugins")
    set(CPACK_DEBIAN_PACKAGE_RECOMMENDS "qt6-wayland, qt6-gtk-platformtheme")
    set(CPACK_DEBIAN_FILE_NAME "DEB-DEFAULT")
    set(CPACK_PACKAGING_INSTALL_PREFIX "/usr")
    set(CPACK_STRIP_FILES ON)
    set(CPACK_GENERATOR "DEB")
    include(CPack)

    set(TAR_PACOTE ${CMAKE_CURRENT_BINARY_DIR}/${NOME_PACOTE}_linux.tar.gz)
    # O .deb precisa dos dois: sem o dpkg-shlibdeps (pacote dpkg-dev), o CPack
    # monta o pacote sem as bibliotecas do Qt nas dependencias, so com um aviso
    find_program(DPKG_DEB_EXEC dpkg-deb)
    find_program(DPKG_SHLIBDEPS_EXEC dpkg-shlibdeps)

    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        set(COMANDO_DEB "")
        if(DPKG_DEB_EXEC AND DPKG_SHLIBDEPS_EXEC)
            set(COMANDO_DEB COMMAND ${CMAKE_CPACK_COMMAND} -G DEB)
        elseif(DPKG_DEB_EXEC)
            set(COMANDO_DEB COMMAND ${CMAKE_COMMAND} -E echo
                "[pacote] .deb nao gerado: falta o dpkg-shlibdeps (sudo apt install dpkg-dev).")
        endif()

        add_custom_target(pacote
            COMMAND ${CMAKE_COMMAND} -E remove_directory ${PASTA_PACOTE}
            COMMAND ${CMAKE_COMMAND} -E rm -f ${TAR_PACOTE}
            COMMAND ${CMAKE_COMMAND} -E make_directory ${PASTA_PACOTE}/licencas
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:mitomagia> ${PASTA_PACOTE}
            COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/dados ${PASTA_PACOTE}/dados
            COMMAND ${CMAKE_COMMAND} -E copy
                    ${CMAKE_CURRENT_SOURCE_DIR}/recursos/icone/mitomagia.png
                    ${CMAKE_CURRENT_SOURCE_DIR}/pacote_linux/LEIAME_LINUX.txt
                    ${CMAKE_CURRENT_SOURCE_DIR}/pacote_linux/demo_semente_14174.sh
                    ${CMAKE_CURRENT_SOURCE_DIR}/pacote_linux/criar_atalho.sh
                    ${PASTA_PACOTE}
            COMMAND ${CMAKE_COMMAND} -E copy
                    ${CMAKE_CURRENT_SOURCE_DIR}/recursos/fontes/OFL_Cinzel.txt
                    ${CMAKE_CURRENT_SOURCE_DIR}/recursos/fontes/OFL_Nunito.txt
                    ${PASTA_PACOTE}/licencas
            COMMAND ${CMAKE_COMMAND} -E tar czf ${TAR_PACOTE} ${NOME_PACOTE}
            ${COMANDO_DEB}
            WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
            DEPENDS mitomagia
            COMMENT "Montando pacote Linux (.tar.gz e .deb)"
            VERBATIM
        )
    else()
        add_custom_target(pacote
            COMMAND ${CMAKE_COMMAND} -E echo "[pacote] So existe na configuracao Release; esta e a '${CMAKE_BUILD_TYPE}'."
            COMMAND ${CMAKE_COMMAND} -E echo "[pacote] Configure com -DCMAKE_BUILD_TYPE=Release e compile o alvo pacote."
            COMMAND ${CMAKE_COMMAND} -E false
            COMMENT "Conferindo a configuracao do pacote"
            VERBATIM
        )
    endif()
endif()
