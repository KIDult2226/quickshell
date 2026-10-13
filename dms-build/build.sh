#!/usr/bin/env bash
# Rebuild the Clavis native plugins that DMS imports:
#   Clavis.WindowPreview  -> dock window thumbnails
#   Clavis.Weather        -> weather popout backend
# Sources: the sparse StatIndet/quickshell checkout in the parent directory.
# The dms binary loads them from QML_IMPORT_PATH (core/cmd/dms/shellapp.go):
#   <shell extract dir>/ClavisModules first, then ~/.local/share/clavis-qml
# Usage: build.sh [install-prefix]   (default: ~/.local/share/clavis-qml)
set -euo pipefail

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
src_root="$(dirname "$here")"
prefix="${1:-$HOME/.local/share/clavis-qml}"
build="$here/build"

cmake -S "$here" -B "$build" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX="$prefix" \
    -DCLAVIS_QML_BUILD_DIR="$prefix"
cmake --build "$build"

echo "=== built modules in $prefix/Clavis:"
find "$prefix/Clavis/WindowPreview" "$prefix/Clavis/Weather" -maxdepth 1 -printf '%f %s bytes\n' | sort
echo "=== upstream commit: $(git -C "$src_root" log -1 --format='%h %s' 2>/dev/null || echo unknown)"
