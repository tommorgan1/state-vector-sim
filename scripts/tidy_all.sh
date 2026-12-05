#!/usr/bin/env bash
# Run clang-tidy on all C++ sources using the build's compile_commands.json.
set -euo pipefail
REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${REPO_ROOT}/build"
cd "${REPO_ROOT}"

if [ ! -f "${BUILD_DIR}/compile_commands.json" ]; then
  cmake -S . -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Release
fi

git ls-files --cached --others --exclude-standard | grep -E '\.(cpp|cc)$' \
  | xargs clang-tidy -p "${BUILD_DIR}" "$@"
