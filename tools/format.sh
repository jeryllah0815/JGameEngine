#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "$0")/.."

if ! command -v clang-format >/dev/null 2>&1; then
    echo "clang-format is not installed."
    exit 1
fi

echo "Formatting JGameEngine..."

find core/src editor/src \
    -type f \
    \( -name '*.h' -o -name '*.cpp' -o -name '*.hpp' \) \
    -exec clang-format -i --style=file {} +

echo "Formatting complete."