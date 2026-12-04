#!/usr/bin/env bash
set -e

# --- Config fastfetch ---
mkdir -p "$HOME/.config"
rm -rf "$HOME/.config/fastfetch"
ln -sfn "$PWD/container/.devcontainer/fastfetch" "$HOME/.config/fastfetch"

# --- Accueil fastfetch ---
MARKER="# >>> portails4 fastfetch >>>"
if ! grep -qF "$MARKER" "$HOME/.bashrc"; then
  cat >> "$HOME/.bashrc" <<'EOF'

# >>> portails4 fastfetch >>>
if [[ $- == *i* ]] && command -v fastfetch >/dev/null 2>&1; then
  fastfetch
fi
# <<< portails4 fastfetch <<<
EOF
fi

