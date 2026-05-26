#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
EXECUTABLE="$PROJECT_ROOT/build/ApocalypseFarmRebirth"

if [[ ! -x "$EXECUTABLE" ]]; then
    echo "Executable not found. Building first..."
    bash "$SCRIPT_DIR/build.sh"
fi

mkdir -p "$PROJECT_ROOT/saves"
cd "$PROJECT_ROOT"
"$EXECUTABLE"
