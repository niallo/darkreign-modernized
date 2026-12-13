# Setup & Retail Data Guide

| Platform | Status | Getting Started | Default Profile (Saves, Settings, Logs) |
| --- | --- | --- | --- |
| **macOS** (Apple Silicon / `arm64`) | **Supported** | [Build with Homebrew](#macos-apple-silicon) | `~/Library/Application Support/DarkReign` |
| **Windows** (`x86_64` / x64) | **Preview** | [Install Setup / ZIP](windows-port.md#install-and-play) or [build with MSYS2 CLANG64](windows-port.md#build-from-source) | `%LOCALAPPDATA%\DarkReignModernized` |
| **Linux** (`x86_64` / x64) | **Headless testing** | [Build and test headlessly](linux.md) | `$XDG_DATA_HOME/darkreign` or `~/.local/share/darkreign` |

See [Game Options](display.md) to choose pathfinding, scaling and CRT effects. The game stores `modernized.ini` and `display.png` in the profile above.

## Choosing Game Data

All three platforms read the same [retail data layout](#runtime-layout). Point the game at the folder containing both `TACTICS.CFG` and `dark/PACKMAN.CFG` (or its parent if that folder is named `app`). Keep your writable profile outside the retail installation. Remembered data locations are stored in the profile's `data_dir.txt`.

Data directory lookup follows this priority order on every platform:

1. Explicit `--data-dir <path>` command-line flag
2. `DARKREIGN_DATA_DIR` environment variable
3. Remembered selection in `<profile>/data_dir.txt`
4. `<profile>/data` (default destination for `setup_gog.sh` on macOS)
5. Bundled resources (when present) or the current working directory

On any platform:
- Pass `--data-dir <path>` for a single launch, or add `--remember-data-dir` to persist a validated selection.
- Pass `--choose-data-dir` to open the native folder picker and replace the remembered location.
- Pass `--user-dir <path>` to use a separate profile directory for testing or isolated saves.
- Headless launches (`--headless`) require a valid data location and cannot open the folder picker.

The engine automatically selects the *Rise of the Shadowhand* expansion when both `dark/PackmnEx.cfg` and `dark/deftxtEx/` are present. Pass `--original` (or use the Windows **Original Game** Start menu shortcut) to play the base game on a combined installation.

## macOS Apple Silicon

### Build from Source

Install Xcode Command Line Tools and the Homebrew dependencies. The build and unit tests run without any game files.

```sh
xcode-select --install
brew install cmake ninja pkg-config sdl3 sdl3_net libvorbis miniupnpc
./scripts/build_macos.sh --test
./scripts/build_macos.sh --debug --test
```

Release and sanitizer (ASan + UBSan) Debug builds go into `build/release/` and `build/debug/` respectively.

### Install Game Assets

Use a directory from your GOG installation or from an installed copy of the original CDs. Choose the directory containing `dark/` and `TACTICS.CFG`. The setup script also recognizes an `app/` subdirectory.

```sh
./scripts/setup_gog.sh --game-dir "/path/to/Dark Reign"
```

You can also extract a GOG offline installer directly:

```sh
brew install innoextract
./scripts/setup_gog.sh --installer "/path/to/setup.exe"
```

The script copies only `dark/`, `TACTICS.CFG`, and `music/` when present. The default destination is `~/Library/Application Support/DarkReign/data`. Use `--data-dest DIR` to change it. Use separate destinations for base and expansion installations to avoid mixing files.

### Play

```sh
./build/release/darkreign
```

On interactive launches (such as double-clicking `Dark Reign.app`), if game data is not found in `~/Library/Application Support/DarkReign/data`, a native folder-picker dialog prompts you to select your extracted GOG or CD folder (containing `dark/` and `TACTICS.CFG`) and remembers the path in `~/Library/Application Support/DarkReign/data_dir.txt`.

You can also skip copying and pass the installation directory directly:

```sh
./build/release/darkreign --data-dir "/path/to/Dark Reign" --user-dir "/path/to/saves-and-logs"
```

### Packaging: `.app` Bundle & Redistributable `.dmg`

**Local `/Applications/Dark Reign.app` install:**

```sh
./scripts/package_macos_app.sh
```

This bundles the Release binary and required Homebrew dylibs into `/Applications/Dark Reign.app`, ad-hoc signs it for Apple Silicon, and converts the GOG `.ico` (if present in your data directory) into `DarkReign.icns`.

**Redistributable macOS `.dmg` (zero retail assets or icons):**

The **Native engine** GitHub Actions workflow builds and mounts the Apple Silicon DMG on macOS, checks the bundled app and saves the image as a workflow artifact. Pushing a version tag such as `v1.2.3` sets the app version to `1.2.3` and publishes both the DMG and Windows installer to the same GitHub release after all checks pass. The automated build uses ad-hoc app signing and has no Apple notarization.

```sh
./scripts/package_macos_dmg.sh
# Set the bundle version for a local release build
DR_APP_VERSION=1.2.3 ./scripts/package_macos_dmg.sh
# Optional Developer ID signing & Apple notarization:
./scripts/package_macos_dmg.sh --sign "Developer ID Application: Your Name (TEAMID)" --notarize "notary-profile"
```

This creates `build/dist/DarkReign-Modernized-macOS-arm64.dmg` containing a clean `Dark Reign.app` (no retail binaries, assets, or icons; includes `libsmacker` LGPLv2.1 notice), an `Applications` symlink, and `README-Install.txt`. End users drag `Dark Reign.app` to Applications and select their own GOG or CD game data folder on first launch.

## Windows x64 (Preview)

Windows x64 runs natively with SDL3 and Direct3D 11, using `%LOCALAPPDATA%\DarkReignModernized` for saves, settings, logs, and `data_dir.txt`.

- **End users:** Run `DarkReign-Modernized-Windows-x64-Setup.exe` and confirm the suggested game folder or browse to your installed GOG or CD copy. Setup offers a desktop shortcut and creates Start menu shortcuts including **Original Game** and **Change Game Folder**. The portable ZIP prompts on first launch if needed.
- **From source:** Build and test with MSYS2 **CLANG64** (`./scripts/build_windows.ps1 -Test`) and package the portable ZIP or Inno Setup installer (`./scripts/package_windows.ps1`).

See the [Windows x64 guide](windows-port.md) for full installation, build, testing, and packaging instructions.

## Linux x64 (Headless)

Linux x64 builds the shared SDL3 engine with Clang and CMake/Ninja and is validated headlessly using `SDL_VIDEODRIVER=dummy` and `SDL_AUDIODRIVER=dummy` on case-sensitive storage. Its default writable profile is `$XDG_DATA_HOME/darkreign` (or `~/.local/share/darkreign`). Desktop rendering (Wayland/X11), hardware audio, and Linux ARM64 still need validation.

See the [Linux x64 guide](linux.md) for dependencies, build commands, and gameplay test instructions.

---

## Runtime Layout

```text
<data-dir>/
├── TACTICS.CFG             # Required: engine configuration
├── dark/                   # Required: core game archives & assets
│   ├── PACKMAN.CFG         # Required: base packfile manifest
│   ├── PackmnEx.cfg        # Required for Rise of the Shadowhand expansion
│   ├── aip/                # AI personality scripts (.aip)
│   ├── deftxt/             # Base unit/building/mission definitions
│   ├── deftxtEx/           # Expansion definitions
│   ├── graphics/           # Sprites, tiles, palettes (.FTG)
│   ├── local/              # Localization / text resources
│   ├── movies/             # Intro & campaign FMVs (.SMK)
│   ├── scenario/           # Campaign & skirmish maps (.MAP / .FTG)
│   ├── shell/              # Menu UI assets & shell audio (SOUNDS.FTG, .SMK)
│   └── sndfx/              # In-game sound effects (.FTG)
└── music/                  # Optional: Redbook CD soundtrack as OGG Vorbis
    ├── Track02.ogg
    ├── Track03.ogg
    ├── ...
    └── Track11.ogg
```


Original CDs use Redbook audio. To play the soundtrack, rip tracks 2 through 11 to OGG Vorbis and name them as shown above. The game can run silently without the music directory.
