#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

cd "$SCRIPT_DIR"

mkdir -p build
cmake -S . -B build
cmake --build build

echo "Build complete: build/ApocalypseFarmRebirth"
