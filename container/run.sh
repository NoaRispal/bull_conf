#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"

NAME="portails4"
IMAGE="portails4-dev"
WS="/home/ubuntu/$(basename "$(dirname "$PWD")")"

# Moteur : podman si dispo, sinon docker (surchargable via CONTAINER_ENGINE)
ENGINE="${CONTAINER_ENGINE:-}"
if [[ -z "$ENGINE" ]]; then
  if command -v docker >/dev/null 2>&1; then ENGINE="docker"
  elif command -v podman >/dev/null 2>&1; then ENGINE="podman"
  else echo "Ni podman ni docker trouvés dans le PATH." >&2; exit 1
  fi
fi

# Podman rootless : aligner l'uid conteneur sur l'uid hôte pour que
# le bind mount appartienne bien à ubuntu (sinon il est possédé par root)
RUN_ARGS=(--user ubuntu)
if [[ "$ENGINE" == podman ]] \
   && "$ENGINE" info --format '{{.Host.Security.Rootless}}' 2>/dev/null | grep -q true; then
  RUN_ARGS+=(--userns=keep-id)
fi

if [[ "${REBUILD:-0}" == 1 ]]; then
  "$ENGINE" rm -f "$NAME" >/dev/null 2>&1 || true
  "$ENGINE" rmi -f "$IMAGE" >/dev/null 2>&1 || true
fi

# Construire l'image si elle n'existe pas
if ! "$ENGINE" image inspect "$IMAGE" >/dev/null 2>&1; then
  "$ENGINE" build -t "$IMAGE" .devcontainer
fi

# Créer le conteneur au premier lancement, sinon le redémarrer
if ! "$ENGINE" container inspect "$NAME" >/dev/null 2>&1; then
  "$ENGINE" run -d --name "$NAME" \
    "${RUN_ARGS[@]}" \
    --security-opt label=disable \
    -v "$(dirname "$PWD")":"$WS" \
    -w "$WS" \
    "$IMAGE" sleep infinity

  # Post-création (config fastfetch, .bashrc) AVANT le shell
  if ! "$ENGINE" exec -w "$WS" "$NAME" bash container/.devcontainer/post-create.sh; then
    echo "Échec de post-create.sh : suppression du conteneur pour repartir propre." >&2
    "$ENGINE" rm -f "$NAME" >/dev/null
    exit 1
  fi
else
  "$ENGINE" start "$NAME" >/dev/null
fi

# Ouvrir le terminal interactif
exec "$ENGINE" exec -it -w "$WS" "$NAME" bash
