#!/usr/bin/env bash
set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${REPO_ROOT}/build"
JOBS=$(nproc 2>/dev/null || echo 4)

cd "${REPO_ROOT}"

echo "=== State Vector Sim Build & Test ==="

echo "[1/3] Configuring with CMake..."
cmake -S . -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Release

echo "[2/3] Building (jobs: ${JOBS})..."
cmake --build "${BUILD_DIR}" --parallel "${JOBS}"

echo "[3/3] Running tests..."
ctest --test-dir "${BUILD_DIR}" --output-on-failure --parallel "${JOBS}" --timeout 30

echo ""
echo "=== Done ==="
