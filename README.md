# Dark Reign Modernized

A modernized, native **SDL3** port of *Dark Reign: The Future of Warfare* and *Rise of the Shadowhand*, built from an AI-assisted decompilation of the original 1997/1998 game engine and verified through automated parity testing and human playtesting.

> **Legal & Asset Notice**
> Building and running unit tests needs only the source and build tools. To play, supply the game assets from your own GOG or original CD installation. The repository includes no game assets or Windows binaries.

## Platform Support

| Platform | Architecture | Status | Notes |
| --- | --- | --- | --- |
| **macOS** | Apple Silicon (`arm64`) | **Supported** | Native SDL3 + Metal, `.app` bundling supported |
| **Linux** | `x86_64` | **Headless testing** | [Build and test](docs/linux.md). Windows interoperability tested under WSL2. Desktop and ARM64 unverified |
| **Windows** | `x86_64` | **Preview** | [Build, installation and validation](docs/windows-port.md). ARM64 pending |

## Features

- **Authentic Gameplay:** Executes the reconstructed original C/C++ simulation, pathfinding, AI, fog-of-war, combat, and mission scripting directly—preserving original gameplay behavior as closely as possible. See [Methodology](docs/methodology.md).
- **Modern Video (SDL3):** 8-bit palettized framebuffer presented via SDL3 (Metal on macOS) with aspect-preserved 4:3 HiDPI/Retina letterboxing, nearest-neighbor scaling, live window resizing, and fullscreen toggle (`Cmd+Enter` / `Alt+Enter`).
- **Native Input:** SDL3 mouse and keyboard handling with software cursor compositing and full Redwin shell + in-game interface dispatch.
- **Audio & Soundtrack:** Real-time SDL3 software mixer replacing Miles Sound System (`AIL_*`) for digital SFX (`.WAV` from `SOUNDS.FTG`), plus Redbook CD soundtrack playback (numbered `music/TrackNN.ogg` files via `libvorbisfile`).
- **FMV & Shell Video:** Vendored standalone C `libsmacker` (`third_party/libsmacker/`, LGPLv2.1, zero FFmpeg dependency) decoding intro/briefing FMVs and animated shell `.SMK` sequences with synchronized palettes and audio.
- **Campaigns, Expansion, Skirmish & Mods:** Freedom Guard and Imperium campaigns, *Rise of the Shadowhand* expansion (with `--original` flag for base-game mode), Instant Action skirmish, custom missions, mod compatibility, and native 64-bit Save/Load.
- **Direct-IP Multiplayer:** TCP lockstep multiplayer via `SDL3_net` with optional UPnP port forwarding (`miniupnpc`).

## Quick Start (Windows x64)

1. Run `DarkReign-Modernized-Windows-x64-Setup.exe` for a per-user install, or extract the entire ZIP and start `darkreign.exe`. Both preview packages are unsigned.
2. Confirm the detected GOG installation or choose the folder containing `TACTICS.CFG` and `dark\PACKMAN.CFG`. Keep that folder available.
3. Press **Alt+Enter** to toggle fullscreen or **Pause/Break** to pause a match. Setup and ZIP builds share saves and settings in `%LOCALAPPDATA%\DarkReignModernized`.

Use **Original Game** or `--original` for the base game on a combined installation. Use **Change Game Folder** or `--choose-data-dir` to switch installations. See the [Windows guide](docs/windows-port.md) for MSYS2 dependencies, build commands, testing and packaging.

To build and test the ZIP from source, install the [MSYS2 CLANG64 dependencies](docs/windows-port.md#build-from-source), then run these commands in PowerShell from the repository root.

```powershell
./scripts/package_windows.ps1 -ZipOnly
```

Extract `build/dist/DarkReign-Modernized-Windows-x64.zip` to run the game with its runtime DLLs.

## Quick Start (macOS Apple Silicon)

### 1. Install Prerequisites

Install Xcode Command Line Tools and Homebrew dependencies:

```sh
brew install cmake ninja pkg-config sdl3 sdl3_net libvorbis miniupnpc
```

### 2. Build and test

```sh
./scripts/build_macos.sh --test
./scripts/build_macos.sh --debug --test
```

The second command enables AddressSanitizer and UndefinedBehaviorSanitizer.

### 3. Install runtime assets

Point the setup script at a GOG or CD installation containing `dark/`, `TACTICS.CFG`, and optionally `music/`.

```sh
./scripts/setup_gog.sh --game-dir "/path/to/Dark Reign"
```

For a GOG offline installer, install `innoextract` and use `./scripts/setup_gog.sh --installer "/path/to/setup.exe"`. Both methods copy assets into `~/Library/Application Support/DarkReign/data`. You can also [use an existing data directory](docs/setup.md) directly.

### 4. Play

```sh
./build/release/darkreign
```

If game data is not yet installed in `~/Library/Application Support/DarkReign/data`, launching `darkreign` (or `Dark Reign.app`) opens a native folder-picker dialog so you can select your extracted GOG or CD game folder once—your selection is saved for future launches.

Optionally package a local macOS app bundle at `/Applications/Dark Reign.app` or build a clean, redistributable `.dmg` (zero retail assets or icons bundled):

```sh
./scripts/package_macos_app.sh      # local /Applications/Dark Reign.app
./scripts/package_macos_dmg.sh      # redistributable build/dist/DarkReign-Modernized-macOS-arm64.dmg
```

## Linux x64 (headless)

Follow the [Linux build guide](docs/linux.md) to compile with Clang and run the tests without a display. The Linux and Windows builds can exchange saves for the tested single-player scenarios. Use matching game data and engine versions. The Linux desktop experience and ARM64 build still need testing.

## Command-Line Options & Shortcuts

| Flag | Description |
| --- | --- |
| `--remember-data-dir` | Remember a validated `--data-dir` selection for future launches |
| `--choose-data-dir` | Prompt for the installation and remember the selected folder |
| `--data-dir <path>` | Installed game folder with `dark/PACKMAN.CFG` and `TACTICS.CFG`. Overrides `DARKREIGN_DATA_DIR` and saved selection |
| `--user-dir <path>` | Writable profile. Defaults to `%LOCALAPPDATA%\DarkReignModernized` on Windows, `~/Library/Application Support/DarkReign` on macOS and [the XDG data directory](docs/linux.md) on Linux |
| `--original` | Run in original *Dark Reign* mode (disable *Rise of the Shadowhand* expansion) |
| `--fullscreen` | Launch directly in fullscreen mode |
| `--mp-host` / `--mp-join <HOST[:PORT]>` | Host or join a Direct-IP TCP multiplayer match |
| `-launch=single -map=Burn` | Launch the Burn mission directly |

Use `Alt+Enter` to toggle fullscreen. On macOS, `Cmd+Enter` also toggles fullscreen and `Cmd+Q` quits.

## Repository Layout

```text
.
├── CMakeLists.txt           # Top-level CMake build definition
├── cmake/                   # Active game translation unit list
├── docs/
│   ├── methodology.md       # AI decompilation, verification, and 64-bit porting methodology
│   ├── setup.md             # Platform setup, GOG extraction, and CD asset guide
│   ├── linux.md             # Linux x64 headless builds and tests
│   └── windows-port.md      # Windows x64 installation, packaging and validation
├── include/                 # Shared engine headers for LP64 and LLP64
├── scripts/
│   ├── setup_gog.sh         # GOG and CD runtime asset installation
│   ├── build_windows.ps1    # Native Windows x64 build and tests
│   ├── package_windows.ps1  # Installer and ZIP
│   ├── test_gameplay.py     # Opt-in installed-data suite
│   ├── build_macos.sh       # macOS Apple Silicon Release/Debug build wrapper
│   ├── package_macos_app.sh # macOS .app bundle packager (local or --dist)
│   └── package_macos_dmg.sh # Redistributable macOS .dmg packager (zero retail assets)
├── src/
│   ├── game/                # Reconstructed Dark Reign engine C/C++ translation units
│   └── platform/            # SDL3 video/input/audio/net/smacker, VFS, Win32 shims, C++ asm replacements
├── tests/                   # Unit and SDL3 smoke tests
└── third_party/
    └── libsmacker/          # Vendored standalone Smacker video decoder (LGPLv2.1)
```

## Documentation

- [**Methodology & Verification**](docs/methodology.md) — How the AI decompilation was produced, why it matches original gameplay behavior, 64-bit modernization, and human verification/improvement of the port.
- [**Setup & Retail Data Guide**](docs/setup.md) — Detailed setup instructions for GOG and original CD assets, and links to Windows and Linux notes.
- [**Windows x64**](docs/windows-port.md) — Installer, ZIP, save compatibility and test results.
- [**Linux x64**](docs/linux.md) — Headless builds, profile paths and gameplay tests.

## Third-Party Licenses

- `third_party/libsmacker/` is licensed under the GNU Lesser General Public License v2.1 (see `third_party/libsmacker/COPYING`).
- Runtime dependencies linked dynamically: SDL3, SDL3_net, libvorbis/libogg, and miniupnpc.
