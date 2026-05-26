#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
IMAGE_NAME="${IMAGE_NAME:-team03_final:latest}"

if ! docker image inspect "$IMAGE_NAME" >/dev/null 2>&1; then
    echo "Docker image '$IMAGE_NAME' not found. Building it first..."
    bash "$PROJECT_ROOT/docker/docker_build.sh"
fi

docker run --rm -it \
    --user "$(id -u):$(id -g)" \
    -v "$PROJECT_ROOT":/app \
    -w /app \
    "$IMAGE_NAME" \
    bash -lc "bash scripts/build.sh && mkdir -p saves && ./build/main"
