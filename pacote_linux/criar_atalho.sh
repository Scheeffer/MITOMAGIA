#!/usr/bin/env bash
# Cria atalhos do MITOMAGIA no menu de aplicativos e na Area de Trabalho,
# apontando para o executavel desta pasta (copia local ou .tar.gz extraido).
#
# O atalho do menu se chama mitomagia-local.desktop, e nao mitomagia.desktop:
# assim ele nao esconde o atalho do pacote .deb quando os dois estao instalados.
# O jogo usa o mesmo nome (NOME_DESKTOP_LOCAL, em src/main.cpp) para o Wayland
# achar o icone da janela.
set -euo pipefail

PASTA="$(cd "$(dirname "$0")" && pwd)"
EXECUTAVEL="$PASTA/MITOMAGIA"
ICONE="$PASTA/mitomagia.png"
NOME_ATALHO="mitomagia-local.desktop"

if [ ! -x "$EXECUTAVEL" ]; then
    echo "Erro: executavel nao encontrado em $EXECUTAVEL" >&2
    exit 1
fi

escrever_atalho() {
    local destino="$1"
    cat > "$destino" <<EOF
[Desktop Entry]
Type=Application
Name=MITOMAGIA (cópia local)
Comment=Jogo de cartas por turnos da mitologia grega
Exec="$EXECUTAVEL"
Path=$PASTA
Icon=$ICONE
Terminal=false
Categories=Game;CardGame;
StartupWMClass=MITOMAGIA
EOF
    chmod +x "$destino"
}

PASTA_APPS="${XDG_DATA_HOME:-$HOME/.local/share}/applications"
mkdir -p "$PASTA_APPS"

# Versoes anteriores deste script gravavam mitomagia.desktop, o mesmo nome do
# atalho do .deb. Apaga esse arquivo antigo so se ele apontar para esta pasta.
ATALHO_ANTIGO="$PASTA_APPS/mitomagia.desktop"
if [ -f "$ATALHO_ANTIGO" ] && grep -qF "Exec=\"$EXECUTAVEL\"" "$ATALHO_ANTIGO"; then
    rm -f "$ATALHO_ANTIGO"
    echo "Atalho antigo removido do menu: $ATALHO_ANTIGO"
fi

escrever_atalho "$PASTA_APPS/$NOME_ATALHO"

if command -v update-desktop-database >/dev/null 2>&1; then
    update-desktop-database "$PASTA_APPS" >/dev/null 2>&1 || true
fi

PASTA_DESKTOP=""
if command -v xdg-user-dir >/dev/null 2>&1; then
    PASTA_DESKTOP="$(xdg-user-dir DESKTOP 2>/dev/null || true)"
fi
if [ -z "$PASTA_DESKTOP" ] || [ "$PASTA_DESKTOP" = "$HOME" ] || [ ! -d "$PASTA_DESKTOP" ]; then
    for candidata in "$HOME/Área de trabalho" "$HOME/Área de Trabalho" "$HOME/Desktop"; do
        if [ -d "$candidata" ]; then
            PASTA_DESKTOP="$candidata"
            break
        fi
    done
fi

if [ -n "$PASTA_DESKTOP" ] && [ -d "$PASTA_DESKTOP" ] && [ "$PASTA_DESKTOP" != "$HOME" ]; then
    ATALHO_DESKTOP="$PASTA_DESKTOP/MITOMAGIA.desktop"
    escrever_atalho "$ATALHO_DESKTOP"
    if command -v gio >/dev/null 2>&1; then
        gio set "$ATALHO_DESKTOP" metadata::trusted true >/dev/null 2>&1 || true
    fi
    echo "Atalho criado na Area de Trabalho: $ATALHO_DESKTOP"
fi

echo "Atalho criado no menu de aplicativos: $PASTA_APPS/$NOME_ATALHO"
