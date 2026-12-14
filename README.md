# Dark Reign Modernized

A modernized, native **SDL3** port of *Dark Reign: The Future of Warfare* and *Rise of the Shadowhand*, built from an AI-assisted decompilation of the original 1997/1998 game engine and verified through automated parity testing and human playtesting.

The demo below shows **tactical zoom**, one of the features we've added to modernize *Dark Reign*. Use the mouse wheel or pinch on a Mac trackpad to see up to nine times as much of the battlefield while the sidebar stays the same size.

https://github.com/user-attachments/assets/289b4fc4-8872-4b59-8f77-bf5b042127c2

At 55% zoom and below, [strategic icons](docs/display.md#strategic-icons) show unit and building classes in team colors. You can select units and issue orders directly on the icons. Choose **Game Options → Icons** to change when they appear.

![Strategic icons at half zoom with two armies and a base on a widescreen battlefield](docs/images/strategic-half.png)

## Quick Start

**Both installers require original Dark Reign game data.** Install your copy from GOG or the original retail CDs first. The installers include the modernized engine only. On macOS, you can also [extract a GOG offline installer](docs/setup.md#install-game-assets).

Choose your platform below or visit the [latest GitHub release](https://github.com/niallo/darkreign-modernized/releases/latest).

| Download | Install and play |
| --- | --- |
| [Windows x64 installer (.exe)](https://github.com/niallo/darkreign-modernized/releases/latest/download/DarkReign-Modernized-Windows-x64-Setup.exe) | Run Setup. Confirm the detected game folder or click **Browse** to select it. Launch **Dark Reign Modernized** from the Start menu. |
| [macOS Apple Silicon (.dmg)](https://github.com/niallo/darkreign-modernized/releases/latest/download/DarkReign-Modernized-macOS-arm64.dmg) | Open the disk image, drag **Dark Reign.app** into **Applications**, then launch it. Select your game folder when prompted. |

Choose the folder containing both `TACTICS.CFG` and `dark/PACKMAN.CFG`. Keep it available after setup. The game reads these files in place and remembers the folder for future launches.

## Platform Support

| Platform | Architecture | Status | Notes |
| --- | --- | --- | --- |
| **macOS** | Apple Silicon (`arm64`) | **Supported** | Native SDL3 + Metal, `.app` and `.dmg` packaging supported. [Setup & packaging](docs/setup.md#macos-apple-silicon) |
| **Windows** | `x86_64` (x64) | **Preview** | Native SDL3 + Direct3D 11, per-user Setup installer and portable ZIP. [Build, install & validation](docs/windows-port.md). ARM64 pending |
| **Linux** | `x86_64` (x64) | **Headless testing** | Case-sensitive VFS & CI tested with dummy SDL drivers; save/multiplayer interop tested with Windows under WSL2. [Build & test](docs/linux.md). Desktop and ARM64 unverified |

## Features

- **[Widescreen battlefield](docs/display.md#battlefield-aspect)** — Auto expands the map to fit windows from 4:3 through 16:9. The original sidebar stays docked to the right. Choose 4:3, 16:10 or 16:9 in Game Options to lock the layout.
- **[Tactical zoom, panning & modern camera hotkeys](docs/display.md#tactical-zoom)** — Roll the wheel or pinch on a Mac trackpad over the battlefield to see up to nine times the area of the current layout (`Cmd+=/−/0` on macOS or `Ctrl+Shift+=/−/0`), swipe with two fingers or middle-mouse drag to pan smoothly, enable optional **WASD** scrolling, jump through recent alerts with **Space**, and save/recall camera bookmarks with **Option+Shift+1–4** / **Option+1–4** (or **Shift+F5–F8** / **F5–F8**). The sidebar and cursor stay the same size.
- **Authentic Gameplay:** Executes the reconstructed original C/C++ simulation, pathfinding, AI, fog-of-war, combat, and mission scripting directly—preserving original gameplay behavior as closely as possible. See [Methodology](docs/methodology.md).
- **Modern Video (SDL3):** 8-bit palettized framebuffer presented via SDL3 (Metal on macOS, Direct3D 11 on Windows) with aspect-preserving HiDPI/Retina presentation, [automatic scaling and optional CRT filters](docs/display.md), live window resizing, and fullscreen toggle (`Alt+Enter`, plus `Cmd+Enter` on macOS).
- **Native Input:** SDL3 mouse and keyboard handling with software cursor compositing and full Redwin shell + in-game interface dispatch.
- **Audio & Soundtrack:** Real-time SDL3 software mixer replacing Miles Sound System (`AIL_*`) for digital SFX (`.WAV` from `SOUNDS.FTG`), plus Redbook CD soundtrack playback (numbered `music/TrackNN.ogg` files via `libvorbisfile`).
- **FMV & Shell Video:** Vendored standalone C `libsmacker` (`third_party/libsmacker/`, LGPLv2.1, zero FFmpeg dependency) decoding intro/briefing FMVs and animated shell `.SMK` sequences with synchronized palettes and audio.
- **Campaigns, Expansion, Skirmish & Mods:** Freedom Guard and Imperium campaigns, *Rise of the Shadowhand* expansion (with `--original` flag for base-game mode), Instant Action skirmish, custom missions, mod compatibility, and cross-platform 64-bit Save/Load.
- **Direct-IP Multiplayer:** TCP lockstep multiplayer via `SDL3_net` with optional UPnP port forwarding (`miniupnpc`).

## Build from Source (macOS Apple Silicon)

Building and running unit tests requires only the source and build tools. You need game data to play.

### 1. Install Prerequisites

Install Xcode Command Line Tools and Homebrew dependencies:

```sh
brew install cmake ninja pkg-config sdl3 sdl3_net libvorbis miniupnpc
```

### 2. Build and Test

```sh
./scripts/build_macos.sh --test
./scripts/build_macos.sh --debug --test
```

The second command enables AddressSanitizer and UndefinedBehaviorSanitizer.

### 3. Install Runtime Assets

Point the setup script at a GOG or CD installation containing `dark/`, `TACTICS.CFG`, and optionally `music/`:

```sh
./scripts/setup_gog.sh --game-dir "/path/to/Dark Reign"
```

For a GOG offline installer, install `innoextract` and use `./scripts/setup_gog.sh --installer "/path/to/setup.exe"`. Both methods copy assets into `~/Library/Application Support/DarkReign/data`. You can also [use an existing data directory](docs/setup.md#choosing-game-data) directly.

### 4. Play and Package

```sh
./build/release/darkreign
```

If game data is not yet installed in `~/Library/Application Support/DarkReign/data`, launching `darkreign` (or `Dark Reign.app`) opens a native folder-picker dialog so you can select your extracted GOG or CD game folder once—your selection is saved for future launches.

Optionally package a local macOS app bundle at `/Applications/Dark Reign.app` or build a clean, redistributable `.dmg` (zero retail assets or icons bundled):

```sh
./scripts/package_macos_app.sh      # local /Applications/Dark Reign.app
./scripts/package_macos_dmg.sh      # redistributable build/dist/DarkReign-Modernized-macOS-arm64.dmg
```

## Windows x64 Preview

### Install and Play

1. Run `DarkReign-Modernized-Windows-x64-Setup.exe` for a per-user install, or extract the entire portable ZIP and start `darkreign.exe`. Both preview packages are unsigned.
2. In Setup, confirm the suggested game folder or browse to your installed GOG or CD copy containing `TACTICS.CFG` and `dark\PACKMAN.CFG`. Keep that folder available. Setup creates Start menu shortcuts and offers a desktop shortcut. The ZIP asks for game files on first launch.
3. Press **Alt+Enter** to toggle fullscreen or **Pause/Break** to pause a match. Setup and ZIP builds share saves, settings, and logs in `%LOCALAPPDATA%\DarkReignModernized`.

Use **Original Game** (or `--original`) for the base game on a combined installation, and **Change Game Folder** (or `--choose-data-dir`) to switch installations.

### Build and Package from Source

Install the [MSYS2 CLANG64 dependencies](docs/windows-port.md#build-from-source), then run in PowerShell from the repository root:

```powershell
./scripts/build_windows.ps1 -Test
./scripts/package_windows.ps1 -ZipOnly
```

Extract `build/dist/DarkReign-Modernized-Windows-x64.zip` to run the game with its runtime DLLs. See the [Windows x64 guide](docs/windows-port.md) for Debug builds, Inno Setup installer packaging, gameplay tests, and validation results.

## Build from Source (Linux x64 — Headless)

The Linux x64 build compiles with Clang and runs automated tests headlessly using SDL's dummy video and audio drivers:

```sh
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy
CC=clang CXX=clang++ cmake -S . -B build/linux -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_ASM_COMPILER=clang
cmake --build build/linux
ctest --test-dir build/linux --output-on-failure --timeout 60
```

Linux and Windows builds can exchange saves and play lockstep multiplayer matches for the tested scenarios using matching game data and engine versions. Desktop rendering (Wayland/X11), hardware audio, and Linux ARM64 still need validation. See the [Linux x64 guide](docs/linux.md) for dependencies, gameplay tests, and XDG profile paths.

## Game Options

Open **Game Options** from the main menu or **Menu → Game Options** during a match. Graphics changes preview immediately. **Auto** picks Integer or Sharp Bilinear scaling to suit the current window. Choose **Classic** for the original nearest-neighbor look. CRT effects start off.

Use **Ctrl+Shift+F7** to cycle scaling, **Ctrl+Shift+F8** for CRT presets and **Ctrl+Shift+F9** to capture the final output. See the [display guide](docs/display.md) for fullscreen, VSync, curvature, scanlines, bloom and `modernized.ini`.

Hold **G** to see the selected units’ sight and attack ranges. Placing a building shows its projected coverage automatically. A small battlefield legend explains the lines and shading for your selection or preview. Smart mode briefly shows the G shortcut on your first eligible selection. Use **Range + LOS (G)** in Game Options to keep coverage visible or turn it off. See the [overlay legend](docs/display.md#range-and-line-of-sight).

### Pathfinding

Click **Pathfinding** to switch between **Enhanced** (default) and **Classic**, then select **OK** to save the setting for future orders.

In Enhanced single-player games, direct moves (including retreats), scatter orders and the first approach to an attack target get a separate budget of up to 2,000 pathfinding steps per simulation tick. This helps large groups start moving sooner. Unit speeds and terrain costs stay the same. AI teams, automatic harvesting and subsequent pursuit use the original scheduler. Multiplayer always uses the original scheduler for all players.

Use `--classic-pathfinding` to lock the setting to Classic for one launch. When you load a mission, the game replays earlier orders with their recorded timing and uses your preference for new orders. Saves containing Enhanced orders require a build that supports save version 4.

## Command-Line Options & Shortcuts

| Flag | Description |
| --- | --- |
| `--data-dir <path>` | Installed game folder with `dark/PACKMAN.CFG` and `TACTICS.CFG`. Overrides `DARKREIGN_DATA_DIR` and any saved selection |
| `--remember-data-dir` | Save a validated `--data-dir` selection for future launches (requires `--data-dir`) |
| `--choose-data-dir` | Prompt for the game installation folder and remember the selected path |
| `--user-dir <path>` | Writable profile directory. Defaults to `~/Library/Application Support/DarkReign` on macOS, `%LOCALAPPDATA%\DarkReignModernized` on Windows, and [the XDG data directory](docs/linux.md#profile-paths-and-desktop-notes) on Linux |
| `--original` | Run in original *Dark Reign* mode (disable *Rise of the Shadowhand* expansion) |
| `--classic-pathfinding` | Use the original search budget for player orders |
| `--fullscreen` | Launch directly in fullscreen mode |
| `--mp-host` / `--mp-join <HOST[:PORT]>` | Host or join a Direct-IP TCP multiplayer match |
| `-launch=single -map=Burn` | Launch the Burn mission directly |

Use `Alt+Enter` to toggle fullscreen and `Pause/Break` to pause or resume a match. On macOS, `Cmd+Enter` also toggles fullscreen and `Cmd+Q` quits cleanly.

## Repository Layout

```text
.
├── CMakeLists.txt           # Top-level CMake build definition
├── cmake/                   # Active game translation unit list
├── docs/
│   ├── display.md           # Scaling, CRT effects, shortcuts and visual tests
│   ├── methodology.md       # AI decompilation, verification, and 64-bit porting methodology
│   ├── setup.md             # Cross-platform setup, retail data layout, and macOS guide
│   ├── windows-port.md      # Windows x64 installation, packaging, and validation
│   └── linux.md             # Linux x64 headless builds and tests
├── include/                 # Shared engine headers for LP64 and LLP64
├── packaging/
│   └── windows/             # Windows Inno Setup installer, manifest, and license notices
├── scripts/
│   ├── build_macos.sh       # macOS Apple Silicon Release/Debug build wrapper
│   ├── package_macos_app.sh # macOS .app bundle packager (local or --dist)
│   ├── package_macos_dmg.sh # Redistributable macOS .dmg packager (zero retail assets)
│   ├── setup_gog.sh         # GOG and CD runtime asset installation (macOS/POSIX)
│   ├── build_windows.ps1    # Native Windows x64 Release/Debug build and test wrapper
│   ├── package_windows.ps1  # Windows x64 Inno Setup installer and portable ZIP packager
│   ├── test_windows_package.py # Windows installer/ZIP verification suite
│   └── test_gameplay.py     # Opt-in cross-platform installed-data gameplay suite
├── src/
│   ├── game/                # Reconstructed Dark Reign engine C/C++ translation units
│   └── platform/            # SDL3 video/input/audio/net/smacker, VFS, Win32 shims, C++ asm replacements
├── tests/                   # Unit and SDL3 smoke tests
└── third_party/
    └── libsmacker/          # Vendored standalone Smacker video decoder (LGPLv2.1)
```

## Documentation

- [**Methodology & Verification**](docs/methodology.md) — How the AI decompilation was produced, why it matches original gameplay behavior, 64-bit (LP64/LLP64) modernization, and human verification/improvement of the port.
- [**Setup & Retail Data Guide**](docs/setup.md) — Cross-platform data selection, retail asset layout, and macOS Apple Silicon build/packaging guide.
- [**Windows x64 Guide**](docs/windows-port.md) — Installer, portable ZIP, MSYS2 build, save compatibility, and validation record.
- [**Linux x64 Guide**](docs/linux.md) — Headless builds, XDG profile paths, and gameplay tests.

## Third-Party Licenses

- `third_party/libsmacker/` is licensed under the GNU Lesser General Public License v2.1 (see `third_party/libsmacker/COPYING`).
- Runtime dependencies linked dynamically: SDL3, SDL3_net, libvorbis/libogg, and miniupnpc.
