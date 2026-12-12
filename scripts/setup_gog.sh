#!/usr/bin/env bash
# Install runtime assets from a GOG installer or an installed GOG or CD game.
set -euo pipefail

usage() {
    echo "Usage: $0 (--installer FILE | --game-dir DIR) [--data-dest DIR]"
    exit "$1"
}

if [[ "$(uname -s)" == Darwin ]]; then
    dest="$HOME/Library/Application Support/DarkReign/data"
else
    dest="${XDG_DATA_HOME:-$HOME/.local/share}/darkreign/data"
fi

source_dir=""
installer=""
while (( $# )); do
    case "$1" in
        -h|--help) usage 0 ;;
        --installer|--game-dir|--data-dest)
            [[ -n "${2:-}" ]] || usage 2
            case "$1" in
                --installer) installer="$2" ;;
                --game-dir) source_dir="$2" ;;
                --data-dest) dest="$2" ;;
            esac
            shift 2 ;;
        *) usage 2 ;;
    esac
done

if [[ -n "$installer" ]]; then
    [[ -z "$source_dir" ]] || usage 2
    command -v innoextract >/dev/null || {
        echo "Install innoextract to unpack the GOG installer." >&2
        exit 1
    }
    source_dir="$(mktemp -d)"
    trap 'rm -rf "$source_dir"' EXIT
    innoextract --silent -d "$source_dir" "$installer"
fi
[[ -n "$source_dir" ]] || usage 2

# CD installations often use uppercase directory names.
shopt -s nocaseglob nullglob
for root in "$source_dir" "$source_dir"/[a]pp; do
    dark=("$root"/[d]ark)
    config=("$root"/[t]actics.cfg)
    music=("$root"/[m]usic)
    if [[ -d "${dark[0]:-}" && -f "${config[0]:-}" ]]; then
        break
    fi
done
if [[ ! -d "${dark[0]:-}" || ! -f "${config[0]:-}" ]]; then
    echo "Expected dark/ and TACTICS.CFG in the game directory." >&2
    exit 1
fi

mkdir -p "$dest"
if [[ ! "$root" -ef "$dest" ]]; then
    rsync -a "${dark[0]}/" "$dest/dark/"
    cp -p "${config[0]}" "$dest/TACTICS.CFG"
    if [[ -d "${music[0]:-}" ]]; then
        rsync -a "${music[0]}/" "$dest/music/"
    fi
fi
echo "Game assets installed in $dest"
