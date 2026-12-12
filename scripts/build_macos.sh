#!/usr/bin/env bash
# Configure and build Dark Reign Modernized on macOS (Apple Silicon / arm64).
#
# Usage:
#   ./scripts/build_macos.sh            # Release build into build/release/darkreign
#   ./scripts/build_macos.sh --debug    # Debug + ASan + UBSan build into build/debug/darkreign
#   ./scripts/build_macos.sh --test     # Also run unit tests via ctest
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"

BUILD_TYPE="Release"
SANITIZERS="OFF"
BUILD_DIR="${REPO_ROOT}/build/release"
RUN_TESTS=0

while [[ $# -gt 0 ]]; do
    case "$1" in
        --debug)
            BUILD_TYPE="Debug"
            SANITIZERS="ON"
            BUILD_DIR="${REPO_ROOT}/build/debug"
            shift
            ;;
        --test)
            RUN_TESTS=1
            shift
            ;;
        -h|--help)
            sed -n '2,8p' "$0" | sed 's/^# \{0,1\}//'
            exit 0
            ;;
        *)
            echo "error: unknown option: $1" >&2
            exit 2
            ;;
    esac
done

# Check required tools
for tool in cmake ninja pkg-config; do
    if ! command -v "${tool}" >/dev/null 2>&1; then
        echo "error: missing required build tool '${tool}'." >&2
        echo "Install dependencies on macOS with:" >&2
        echo "  brew install cmake ninja pkg-config sdl3 sdl3_net libvorbis miniupnpc" >&2
        exit 1
    fi
done

JOBS="$(sysctl -n hw.ncpu 2>/dev/null || echo 8)"

cmake -S "${REPO_ROOT}" -B "${BUILD_DIR}" -G Ninja \
    -DCMAKE_BUILD_TYPE="${BUILD_TYPE}" \
    -DDR_SANITIZERS="${SANITIZERS}"

cmake --build "${BUILD_DIR}" --target darkreign -j "${JOBS}"

if [[ "${RUN_TESTS}" -eq 1 ]]; then
    cmake --build "${BUILD_DIR}" -j "${JOBS}"
    ctest --test-dir "${BUILD_DIR}" --output-on-failure --timeout 60
fi

echo ""
echo "Built ${BUILD_TYPE} binary: ${BUILD_DIR}/darkreign"
echo "Run with:"
echo "  ${BUILD_DIR}/darkreign"
echo "  # or specify a custom game data path:"
echo "  ${BUILD_DIR}/darkreign --data-dir /path/to/darkreign/data"
