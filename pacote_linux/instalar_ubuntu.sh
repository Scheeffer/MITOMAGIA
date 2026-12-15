#!/usr/bin/env bash
# Compila, testa e instala o MITOMAGIA em sistemas baseados em Ubuntu/Debian
# (Ubuntu, Linux Mint, Zorin OS, Pop!_OS, Debian).
#
# Uso:
#   ./pacote_linux/instalar_ubuntu.sh            # instala dependencias, compila, testa e cria atalhos
#   ./pacote_linux/instalar_ubuntu.sh --sem-apt  # pula a etapa do apt (dependencias ja instaladas)
set -euo pipefail

RAIZ="$(cd "$(dirname "$0")/.." && pwd)"
PASTA_BUILD="$RAIZ/build-linux"
# Copia local, em maiusculas. O pacote .deb usa outra pasta (~/.local/share/mitomagia),
# para desinstalar uma nao apagar o historico da outra
PASTA_DESTINO="${XDG_DATA_HOME:-$HOME/.local/share}/MITOMAGIA"
USAR_APT=1

for arg in "$@"; do
    case "$arg" in
        --sem-apt)
            USAR_APT=0
            ;;
        -h|--help)
            echo "Uso: $0 [--sem-apt]"
            echo "  Compila o MITOMAGIA em modo Release, roda os testes e instala em $PASTA_DESTINO."
            exit 0
            ;;
        *)
            echo "Opcao desconhecida: $arg" >&2
            exit 1
            ;;
    esac
done

echo "==> Verificando dependencias de compilacao..."
FALTANDO=()
command -v cmake >/dev/null 2>&1 || FALTANDO+=(cmake)
command -v g++ >/dev/null 2>&1 || FALTANDO+=(g++)
if command -v dpkg >/dev/null 2>&1; then
    dpkg -s qt6-base-dev >/dev/null 2>&1 || FALTANDO+=(qt6-base-dev)
fi

if [ "${#FALTANDO[@]}" -gt 0 ]; then
    if [ "$USAR_APT" -eq 1 ] && command -v apt-get >/dev/null 2>&1; then
        echo "==> Instalando pacotes via apt: ${FALTANDO[*]}"
        sudo apt-get update
        sudo apt-get install -y "${FALTANDO[@]}"
    else
        echo "Erro: faltam dependencias: ${FALTANDO[*]}" >&2
        echo "Instale com: sudo apt update && sudo apt install -y cmake g++ qt6-base-dev" >&2
        exit 1
    fi
fi

echo "==> Configurando build Release..."
cmake -S "$RAIZ" -B "$PASTA_BUILD" -DCMAKE_BUILD_TYPE=Release

echo "==> Compilando MITOMAGIA e testes..."
NPROC="$(nproc 2>/dev/null || echo 2)"
cmake --build "$PASTA_BUILD" -j"$NPROC"

echo "==> Executando testes do modelo..."
ctest --test-dir "$PASTA_BUILD" --output-on-failure

echo "==> Instalando em $PASTA_DESTINO..."
mkdir -p "$PASTA_DESTINO"
cp "$PASTA_BUILD/MITOMAGIA" "$PASTA_DESTINO/"
# Substitui dados/ mantendo historico.txt e opcoes.txt do usuario intactos
rm -rf "$PASTA_DESTINO/dados"
cp -r "$RAIZ/dados" "$PASTA_DESTINO/dados"
cp "$RAIZ/recursos/icone/mitomagia.png" "$PASTA_DESTINO/"
cp "$RAIZ/pacote_linux/LEIAME_LINUX.txt" "$PASTA_DESTINO/"
cp "$RAIZ/pacote_linux/demo_semente_14174.sh" "$PASTA_DESTINO/"
cp "$RAIZ/pacote_linux/criar_atalho.sh" "$PASTA_DESTINO/"
chmod +x "$PASTA_DESTINO/MITOMAGIA" "$PASTA_DESTINO/demo_semente_14174.sh" "$PASTA_DESTINO/criar_atalho.sh"

echo "==> Criando atalhos..."
"$PASTA_DESTINO/criar_atalho.sh"

echo ""
echo "MITOMAGIA instalado com sucesso!"
echo "  - Abra pelo menu de aplicativos ou pelo atalho na Area de Trabalho."
echo "  - Para rodar a demonstracao (semente 14174): \"$PASTA_DESTINO/demo_semente_14174.sh\""
echo "  - Para desinstalar: rm -rf \"$PASTA_DESTINO\" \"${XDG_DATA_HOME:-$HOME/.local/share}/applications/mitomagia-local.desktop\""
echo "    e apague o atalho MITOMAGIA da Area de Trabalho."
