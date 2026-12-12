# Building and playing Dark Reign Modernized

| Platform | Getting started | Default saves, settings and logs |
| --- | --- | --- |
| Windows x64 preview | [Install Setup or extract the ZIP](windows-port.md#install-and-play) or [build with MSYS2 CLANG64](windows-port.md#build-from-source) | `%LOCALAPPDATA%\DarkReignModernized` |
| macOS Apple Silicon | [Build with Homebrew](#build-from-source) | `~/Library/Application Support/DarkReign` |
| Linux x64 | [Build and test headlessly](linux.md) | `$XDG_DATA_HOME/darkreign` or `~/.local/share/darkreign` |

## Choose game data

All three builds read the same [retail data layout](#runtime-layout). Select the folder containing both `TACTICS.CFG` and `dark/PACKMAN.CFG`, or its parent if that folder is named `app`. Keep your writable profile outside the retail installation. The game stores its remembered path in the profile's `data_dir.txt`.

On Windows, Setup creates **Original Game** and **Change Game Folder** shortcuts. The ZIP uses the same profile. To select a new install with the ZIP, run `.\darkreign.exe --choose-data-dir` in PowerShell from the extracted directory. To use the base game, run `.\darkreign.exe --original`.

On any platform, pass `--data-dir <path>` for one launch or add `--remember-data-dir` to save that choice. For a separate test profile, pass `--user-dir <path>`. Headless launches require a valid data location and cannot open the folder picker.

## macOS Apple Silicon

### Build from source

Install Xcode Command Line Tools and the Homebrew dependencies. The build and unit tests run without any game files.

```sh
xcode-select --install
brew install cmake ninja pkg-config sdl3 sdl3_net libvorbis miniupnpc
./scripts/build_macos.sh --test
./scripts/build_macos.sh --debug --test
```

Release and sanitizer builds go into `build/release/` and `build/debug/` respectively.

### Install game assets

Use a directory from your GOG installation or from an installed copy of the original CDs. Choose the directory containing `dark/` and `TACTICS.CFG`. The setup script also recognizes an `app/` subdirectory.

```sh
./scripts/setup_gog.sh --game-dir "/path/to/Dark Reign"
```

You can also extract a GOG offline installer directly.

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

The launcher selects the expansion when both `dark/PackmnEx.cfg` and `dark/deftxtEx/` are present. Use `--original` to select the base game with a combined installation. An explicit `--data-dir` takes priority over `DARKREIGN_DATA_DIR`, the saved folder picker path, the default installation, and bundled assets.

### Packaging: `.app` Bundle & Redistributable `.dmg`

**Local `/Applications/Dark Reign.app` install:**

```sh
./scripts/package_macos_app.sh
```

This bundles the Release binary and required Homebrew dylibs into `/Applications/Dark Reign.app`, ad-hoc signs it for Apple Silicon, and converts the GOG `.ico` (if present in your data directory) into `DarkReign.icns`.

**Redistributable macOS `.dmg` (zero retail assets or icons):**

```sh
./scripts/package_macos_dmg.sh
# Optional Developer ID signing & Apple notarization:
./scripts/package_macos_dmg.sh --sign "Developer ID Application: Your Name (TEAMID)" --notarize "notary-profile"
```

This creates `build/dist/DarkReign-Modernized-macOS-arm64.dmg` containing a clean `Dark Reign.app` (no retail binaries, assets, or icons; includes `libsmacker` LGPLv2.1 notice), an `Applications` symlink, and `README-Install.txt`. End users drag `Dark Reign.app` to Applications and select their own GOG or CD game data folder on first launch.

---

## Runtime layout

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
