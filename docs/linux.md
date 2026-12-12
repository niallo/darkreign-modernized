# Linux x64 headless build

The Linux x64 (`x86_64`) build shares the simulation, saves, and SDL3 runtime with [macOS (Apple Silicon)](setup.md#macos-apple-silicon) and [Windows x64](windows-port.md). The automated checks use SDL's dummy video and audio drivers, exercising simulation and input without opening a window or playing sound.

The port was tested on case-sensitive storage under Ubuntu 22.04 in WSL2. The [validation record](windows-port.md#validation-checklist) includes Windows and Linux save exchanges and six Linux-hosted matches with a Windows client. The [Ubuntu 24.04 CI job](../.github/workflows/native.yml) builds the engine and runs the tests that require no retail data. Desktop rendering under Wayland or X11, hardware audio, and Linux ARM64 still need validation.

## Build and test

Use Clang with C++20 support, CMake 3.24 or newer, Ninja, pkg-config and the development files for SDL3, SDL3_net, Vorbis/Ogg and miniupnpc. The CI workflow shows how to build SDL 3.2.20 and SDL_net 3.2.0 from verified archives if your distribution lacks the development packages. If you installed both into a local prefix, add `-DCMAKE_PREFIX_PATH=/path/to/prefix` to the configure command.

From the repository root, run these commands in one shell.

```sh
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy
CC=clang CXX=clang++ cmake -S . -B build/linux -G Ninja \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_ASM_COMPILER=clang
cmake --build build/linux
ctest --test-dir build/linux --output-on-failure --timeout 60
```

## Run with game data

Set `game` to your installed [game folder](setup.md#runtime-layout). Keep the dummy drivers enabled for these headless checks.

```sh
game="/path/to/Dark Reign"
./build/linux/darkreign --headless --data-dir "$game" --max-ticks 100 -launch=single -map=Burn
```

To run the optional media tests and scripted gameplay suite, use an English GOG installation with the expansion and soundtrack. The Python runner creates temporary profiles. The optional `--multiplayer` check starts a host and client on loopback port 29674.

```sh
cmake -S . -B build/linux -DDR_TEST_DATA_DIR="$game"
cmake --build build/linux
ctest --test-dir build/linux --output-on-failure --timeout 60
python3 scripts/test_gameplay.py build/linux/darkreign "$game" --multiplayer
```

## Profile paths and desktop notes

The default writable profile is `$XDG_DATA_HOME/darkreign` when `XDG_DATA_HOME` is an absolute path, or `~/.local/share/darkreign` otherwise. Pass `--user-dir` to keep test saves separate. Run `unset SDL_VIDEODRIVER SDL_AUDIODRIVER` before trying an interactive desktop session.
