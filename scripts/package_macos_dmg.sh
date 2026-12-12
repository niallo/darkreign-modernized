#!/usr/bin/env bash
# Build a clean, redistributable macOS Apple Silicon (arm64) .dmg containing
# Dark Reign.app (zero copyrighted game assets or retail binaries), an
# Applications symlink, and end-user installation instructions.
#
# Usage:
#   ./scripts/package_macos_dmg.sh [options]
#
# Options:
#   --out <path>                Output .dmg path
#                               (default: build/dist/DarkReign-Modernized-macOS-arm64.dmg)
#   --sign <identity>           Codesign identity for .app and .dmg (default: "-" ad-hoc)
#   --notarize <profile>        Optional notarytool keychain profile (requires Developer ID --sign)
#   -h, --help                  Show this help
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"

DMG_OUT="${REPO_ROOT}/build/dist/DarkReign-Modernized-macOS-arm64.dmg"
SIGN_ID="-"
NOTARIZE_PROFILE=""

usage() {
    sed -n '2,14p' "$0" | sed 's/^# \{0,1\}//'
    exit "${1:-0}"
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --out)       DMG_OUT="$2"; shift 2 ;;
        --sign)      SIGN_ID="$2"; shift 2 ;;
        --notarize)  NOTARIZE_PROFILE="$2"; shift 2 ;;
        -h|--help)   usage 0 ;;
        *)           echo "error: unknown option: $1" >&2; usage 2 ;;
    esac
done

STAGE_DIR="$(mktemp -d /tmp/dr-dmg-stage.XXXXXX)"
trap 'rm -rf "${STAGE_DIR}"' EXIT

DMG_ROOT="${STAGE_DIR}/Dark Reign Modernized"
mkdir -p "${DMG_ROOT}"

echo "[dmg] Building redistributable Dark Reign.app..."
"${SCRIPT_DIR}/package_macos_app.sh" --dist --sign "${SIGN_ID}" --out "${DMG_ROOT}/Dark Reign.app"

ln -s /Applications "${DMG_ROOT}/Applications"

cat > "${DMG_ROOT}/README-Install.txt" <<'EOF'
Dark Reign Modernized (macOS Apple Silicon)
===========================================

This download contains ONLY the modernized SDL3 game engine and its open-source
runtime libraries. It contains NO copyrighted game assets or retail binaries.

1. Install the App
------------------
Drag "Dark Reign.app" into the "Applications" folder.

If macOS Gatekeeper warns that the app is from an unidentified developer
(for ad-hoc signed community builds), run in Terminal:

    xattr -dr com.apple.quarantine "/Applications/Dark Reign.app"

2. Supply Your Own Game Data (GOG or Retail CD)
-----------------------------------------------
You need the game assets from a legally owned copy of Dark Reign + Rise of the
Shadowhand (GOG 1.4 hotfix 57028 or original retail CDs):

  - dark/          (required)
  - TACTICS.CFG    (required)
  - music/         (optional: Track02.ogg .. Track11.ogg for soundtrack)

On macOS, you can extract the GOG offline installer with Homebrew innoextract:

    brew install innoextract
    innoextract -d ~/DarkReignData "/path/to/setup_dark_reign__rise_of_the_shadowhand_1.4_hotfix_(57028).exe"

3. Launch & Select Your Data Folder
-----------------------------------
Open "Dark Reign.app". On first launch, if game data is not already in
~/Library/Application Support/DarkReign/data, Dark Reign will display a folder
picker dialog so you can select your extracted game folder once (it remembers
your choice for future launches).

Shortcuts:
  Cmd+Enter or Alt+Enter   Toggle fullscreen / windowed (4:3 aspect-preserved)
  Cmd+Q                    Quit cleanly
EOF

mkdir -p "$(dirname "${DMG_OUT}")"
rm -f "${DMG_OUT}"

echo "[dmg] Creating compressed UDZO disk image -> ${DMG_OUT}..."
hdiutil create \
    -volname "Dark Reign Modernized" \
    -srcfolder "${DMG_ROOT}" \
    -ov \
    -format UDZO \
    -imagekey zlib-level=9 \
    "${DMG_OUT}" >/dev/null

if [[ "${SIGN_ID}" != "-" ]]; then
    echo "[dmg] Signing ${DMG_OUT}..."
    codesign --force --sign "${SIGN_ID}" --timestamp "${DMG_OUT}"
fi

if [[ -n "${NOTARIZE_PROFILE}" ]]; then
    echo "[dmg] Submitting ${DMG_OUT} for Apple notarization (profile=${NOTARIZE_PROFILE})..."
    xcrun notarytool submit "${DMG_OUT}" --keychain-profile "${NOTARIZE_PROFILE}" --wait
    xcrun stapler staple "${DMG_OUT}"
fi

DMG_SIZE="$(du -h "${DMG_OUT}" | awk '{print $1}')"
echo ""
echo "[dmg] Done: ${DMG_OUT} (${DMG_SIZE})"
echo "[dmg] Contains: Dark Reign.app (zero retail assets), Applications symlink, README-Install.txt"
