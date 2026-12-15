#!/usr/bin/env bash
# MITOMAGIA: abre o jogo com a semente da demonstracao (escolha o Zeus).
set -euo pipefail

PASTA="$(cd "$(dirname "$0")" && pwd)"

if [ -x "$PASTA/MITOMAGIA" ]; then
    exec "$PASTA/MITOMAGIA" --semente 14174
elif command -v mitomagia >/dev/null 2>&1; then
    exec mitomagia --semente 14174
else
    echo "Erro: executavel MITOMAGIA nao encontrado." >&2
    exit 1
fi
