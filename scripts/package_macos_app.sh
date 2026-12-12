#!/usr/bin/env bash
# Package Dark Reign Modernized (Release macOS arm64 + SDL3) as a self-contained macOS .app bundle.
#
# Usage:
#   ./scripts/package_macos_app.sh [options] [data_dir] [app_dest]
#
# Options:
#   --dist               Build a clean redistributable .app (no retail .ico, no user data copy)
#   --out <path>         Destination .app path (default: /Applications/Dark Reign.app)
#   --sign <identity>    Codesign identity (default: "-" for ad-hoc signing)
#   -h, --help           Show this help
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
RELEASE_BIN="${REPO_ROOT}/build/release/darkreign"
PERSIST_DATA="${HOME}/Library/Application Support/DarkReign/data"
APP_VERSION="${DR_APP_VERSION:-0.1.5}"
if [[ ! "$APP_VERSION" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo "error: DR_APP_VERSION must be a three-part numeric version" >&2
    exit 1
fi

DIST_MODE=0
SIGN_ID="-"
DATA_SRC=""
APP_DEST=""

usage() {
    sed -n '2,12p' "$0" | sed 's/^# \{0,1\}//'
    exit "${1:-0}"
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --dist)       DIST_MODE=1; shift ;;
        --out)        APP_DEST="$2"; shift 2 ;;
        --sign)       SIGN_ID="$2"; shift 2 ;;
        -h|--help)    usage 0 ;;
        -*)           echo "error: unknown option: $1" >&2; usage 2 ;;
        *)
            if [[ -z "${DATA_SRC}" ]]; then
                DATA_SRC="$1"
            elif [[ -z "${APP_DEST}" ]]; then
                APP_DEST="$1"
            else
                echo "error: unexpected argument: $1" >&2; usage 2
            fi
            shift
            ;;
    esac
done

DATA_SRC="${DATA_SRC:-${PERSIST_DATA}}"
APP_DEST="${APP_DEST:-/Applications/Dark Reign.app}"

if [[ ! -x "${RELEASE_BIN}" ]]; then
    echo "[package] Release binary missing; building via scripts/build_macos.sh..."
    "${SCRIPT_DIR}/build_macos.sh"
fi

if [[ "${DIST_MODE}" -eq 0 && "${DATA_SRC}" != "${PERSIST_DATA}" && -d "${DATA_SRC}/dark" && ! -d "${PERSIST_DATA}/dark" ]]; then
    echo "[package] Copying game data to ${PERSIST_DATA}..."
    mkdir -p "${PERSIST_DATA}"
    rsync -a "${DATA_SRC}/" "${PERSIST_DATA}/"
fi

STAGE_DIR="$(mktemp -d /tmp/dr-app-stage.XXXXXX)"
trap 'rm -rf "${STAGE_DIR}"' EXIT

APP_BUNDLE="${STAGE_DIR}/Dark Reign.app"
CONTENTS="${APP_BUNDLE}/Contents"
MACOS_DIR="${CONTENTS}/MacOS"
FRAMEWORKS_DIR="${CONTENTS}/Frameworks"
RESOURCES_DIR="${CONTENTS}/Resources"
LICENSES_DIR="${RESOURCES_DIR}/LICENSES"

mkdir -p "${MACOS_DIR}" "${FRAMEWORKS_DIR}" "${RESOURCES_DIR}" "${LICENSES_DIR}"

cp "${RELEASE_BIN}" "${MACOS_DIR}/darkreign"
chmod +x "${MACOS_DIR}/darkreign"

# Include third-party license notices
if [[ -f "${REPO_ROOT}/third_party/libsmacker/COPYING" ]]; then
    cp "${REPO_ROOT}/third_party/libsmacker/COPYING" "${LICENSES_DIR}/libsmacker-LGPL-2.1.txt"
fi

BREW_PREFIX="$(brew --prefix 2>/dev/null || echo /opt/homebrew)"
# Follow the ABI version linked by the runner's Homebrew installation.
MINIUPNPC_PATH="$(otool -L "${RELEASE_BIN}" | awk '$1 ~ /libminiupnpc[.0-9]*\.dylib$/ {print $1}')"
DYLIBS=(
    "${BREW_PREFIX}/opt/sdl3/lib/libSDL3.0.dylib"
    "${BREW_PREFIX}/opt/sdl3_net/lib/libSDL3_net.0.dylib"
    "${BREW_PREFIX}/opt/miniupnpc/lib/${MINIUPNPC_PATH##*/}"
    "${BREW_PREFIX}/opt/libvorbis/lib/libvorbisfile.3.dylib"
    "${BREW_PREFIX}/opt/libvorbis/lib/libvorbis.0.dylib"
    "${BREW_PREFIX}/opt/libogg/lib/libogg.0.dylib"
)

for lib in "${DYLIBS[@]}"; do
    if [[ ! -f "${lib}" ]]; then
        echo "ERROR: Required dylib not found: ${lib}" >&2
        exit 1
    fi
    base="$(basename "${lib}")"
    cp -L "${lib}" "${FRAMEWORKS_DIR}/${base}"
    chmod 755 "${FRAMEWORKS_DIR}/${base}"
    install_name_tool -id "@rpath/${base}" "${FRAMEWORKS_DIR}/${base}"
done

for f in "${FRAMEWORKS_DIR}"/*.dylib; do
    while IFS= read -r dep; do
        dep_base="$(basename "${dep}")"
        if [[ -f "${FRAMEWORKS_DIR}/${dep_base}" ]]; then
            install_name_tool -change "${dep}" "@loader_path/${dep_base}" "${f}"
        fi
    done < <(otool -L "${f}" | tail -n +2 | awk '{print $1}' | grep "^${BREW_PREFIX}/" || true)
done

while IFS= read -r dep; do
    dep_base="$(basename "${dep}")"
    if [[ -f "${FRAMEWORKS_DIR}/${dep_base}" ]]; then
        install_name_tool -change "${dep}" "@executable_path/../Frameworks/${dep_base}" "${MACOS_DIR}/darkreign"
    fi
done < <(otool -L "${MACOS_DIR}/darkreign" | tail -n +2 | awk '{print $1}' | grep "^${BREW_PREFIX}/" || true)

# Only convert a local GOG .ico for personal installs (never in --dist mode)
ICON_ENTRY=""
if [[ "${DIST_MODE}" -eq 0 ]]; then
    ICON_SRC=""
    for candidate in \
        "${PERSIST_DATA}/goggame-1207658904.ico" \
        "${DATA_SRC}/goggame-1207658904.ico" \
        "${PERSIST_DATA}/gfw_high_exp.ico" \
        "${DATA_SRC}/gfw_high_exp.ico"; do
        if [[ -f "${candidate}" ]]; then
            ICON_SRC="${candidate}"
            break
        fi
    done

    if [[ -n "${ICON_SRC}" ]]; then
        ICONSET="${STAGE_DIR}/DarkReign.iconset"
        mkdir -p "${ICONSET}"
        BASE_PNG="${STAGE_DIR}/icon_base.png"
        sips -s format png "${ICON_SRC}" --out "${BASE_PNG}" >/dev/null
        for sz in 16 32 64 128 256 512; do
            sips -z "${sz}" "${sz}" "${BASE_PNG}" --out "${ICONSET}/icon_${sz}x${sz}.png" >/dev/null
            sz2=$((sz * 2))
            if [[ ${sz2} -le 512 ]]; then
                sips -z "${sz2}" "${sz2}" "${BASE_PNG}" --out "${ICONSET}/icon_${sz}x${sz}@2x.png" >/dev/null
            fi
        done
        iconutil -c icns "${ICONSET}" -o "${RESOURCES_DIR}/DarkReign.icns"
        ICON_ENTRY="    <key>CFBundleIconFile</key>
    <string>DarkReign</string>"
        echo "[package] Generated DarkReign.icns from ${ICON_SRC}"
    fi
fi

cat > "${CONTENTS}/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleDevelopmentRegion</key>
    <string>en</string>
    <key>CFBundleDisplayName</key>
    <string>Dark Reign</string>
    <key>CFBundleExecutable</key>
    <string>darkreign</string>
${ICON_ENTRY}
    <key>CFBundleIdentifier</key>
    <string>org.darkreign-modernized.darkreign</string>
    <key>CFBundleInfoDictionaryVersion</key>
    <string>6.0</string>
    <key>CFBundleName</key>
    <string>Dark Reign</string>
    <key>CFBundlePackageType</key>
    <string>APPL</string>
    <key>CFBundleShortVersionString</key>
    <string>${APP_VERSION}</string>
    <key>CFBundleVersion</key>
    <string>${APP_VERSION}</string>
    <key>LSApplicationCategoryType</key>
    <string>public.app-category.strategy-games</string>
    <key>LSMinimumSystemVersion</key>
    <string>14.0</string>
    <key>NSHighResolutionCapable</key>
    <true/>
</dict>
</plist>
EOF

SIGN_FLAGS=(--force --sign "${SIGN_ID}")
if [[ "${SIGN_ID}" != "-" ]]; then
    SIGN_FLAGS+=(--options runtime --timestamp)
fi

for f in "${FRAMEWORKS_DIR}"/*.dylib; do
    codesign "${SIGN_FLAGS[@]}" "${f}" >/dev/null
done
codesign "${SIGN_FLAGS[@]}" "${MACOS_DIR}/darkreign" >/dev/null
codesign "${SIGN_FLAGS[@]}" --deep "${APP_BUNDLE}" >/dev/null

mkdir -p "$(dirname "${APP_DEST}")"
rm -rf "${APP_DEST}"
cp -R "${APP_BUNDLE}" "${APP_DEST}"
codesign --verify --deep --strict "${APP_DEST}"

echo "[package] Built: ${APP_DEST}"
if [[ "${DIST_MODE}" -eq 1 ]]; then
    echo "[package] Mode: redistributable (zero retail assets or icons bundled)"
else
    echo "[package] Game data: ${PERSIST_DATA}"
    echo "[package] Launch via Finder/Spotlight or: open \"${APP_DEST}\""
fi
