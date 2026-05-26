#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
EXECUTABLE="$SCRIPT_DIR/build/ApocalypseFarmRebirth"

cd "$SCRIPT_DIR"

if [[ ! -x "$EXECUTABLE" ]]; then
    echo "Executable not found. Building first..."
    bash "$SCRIPT_DIR/build.sh"
fi

cd "$SCRIPT_DIR/build"
./ApocalypseFarmRebirth
