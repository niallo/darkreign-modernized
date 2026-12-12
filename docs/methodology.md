# Methodology & Verification

*Dark Reign Modernized* is a native 64-bit SDL3 port built directly on top of an AI-assisted decompilation of the original Windows i386 game engine (`dkreign.exe`, Visual C++ 4.20, GOG *Dark Reign + Rise of the Shadowhand* 1.4 hotfix 57028).

This document explains how the source code was recovered, why the port matches original gameplay behavior as closely as possible, how 64-bit and modern OS adaptations were validated, and the role of human verification and improvement.

---

## 1. Why Decompilation Instead of a Clean-Room Rewrite?

Classic real-time strategy engines are notoriously sensitive to subtle implementation details:
- **Pathfinding & steering:** Region-grid compression, tile passability, turn-rate hysteresis, and unit collision avoidance.
- **AI & mission scripting:** Strategic grid evaluation, squad assignment, AIP plan parsing, harvester/repair credit accounting, and trigger timing.
- **Combat & economy:** Weapon targeting/auto-acquire, tenacity/pursuit rules, build-queue state transitions, power usage, and veterancy.
- **UI & data formats:** Custom `.FTG` pack archives, `MAP_` region caches, Redwin shell dialogs, and `.SMK` video/palette synchronization.

A clean-room engine rewrite inevitably diverges on dozens of small edge cases that change how missions play and feel. By recovering the original engine functions into ordinary C/C++ and verifying them against the retail binary first, *Dark Reign Modernized* runs the **actual original game logic** rather than an approximation.

---

## 2. AI-Assisted Decompilation Pipeline

The source code in `src/game/` and `include/` was produced in a separate decompilation workbench targeting the original 1.4 Windows i386 engine (`dkreign.exe`, preferred base `0x00400000`, entry RVA `0x000d8b30`), matching the unpacked executable shipped in the current GOG *Dark Reign + Rise of the Shadowhand* **1.4 hotfix (57028)** release (3,852,288 bytes):

1. **Binary Analysis & Evidence Mining:** Function boundaries, call graphs, `Game_Assert` expressions, source file paths, `Tfparse` field offsets, and save-state record descriptors were extracted from the preferred-base PE image.
2. **Multi-Agent AI Recovery:** Coordinated AI coding agents iteratively reconstructed functions into readable C/C++ translation units, recovering shared struct layouts, calling conventions, and symbol bindings.
3. **Compiler-in-the-Loop Verification (VC 4.20):** Every recovered function was compiled with the original historical Visual C++ 4.20 compiler profile and compared against the retail binary:
   - **Byte-Exact / Matching Tier (3,655 functions):** Verified instruction-for-instruction, byte-for-byte, and relocation-for-relocation against the original retail code (1,910 strictly exact + 1,745 matching-tier functions).
   - **Behavioral Tier (1,201 functions):** Complete, ordinary C/C++ reconstructions whose control flow, side effects, ABI, and dependency identities were audited against retail disassembly where exact compiler codegen was not required.
   - **Total recovered scope:** **4,856 functions** (~1.20 MB of `.text`) consolidated into 2,793 C/C++ translation units before the native data migration.

Because over three-quarters of the recovered functions compile back to the exact retail machine code under VC 4.20—and the remainder were semantically audited against the same binary—the underlying simulation logic matches the 1997/1998 release with extraordinarily high fidelity.

---

## 3. Porting to 64-bit Platforms and SDL3

The original Windows i386 engine used 32-bit integers, longs, and pointers (ILP32). macOS (Apple Silicon) and Linux x64 use LP64, where both `long` and pointers are 64 bits. Windows x64 uses LLP64, where pointers widen to 64 bits while `long` stays 32 bits. All three targets build the same simulation with Clang and C++20.

### 3.1 Pointer Width and Data Layout

The historical `DR_PORT_LP64` switch enables the wide-pointer layouts on all three targets. Address-sized values use `dr_iptr` and `dr_uptr`. Fixed-width fields keep serialized values consistent across platforms. [Windows and Linux validation](windows-port.md#validation-checklist) includes byte-for-byte comparisons of scripted saves, cross-loading, and multiplayer state checks.

- **Zero pointer truncation:** Compiled with `-Werror=pointer-to-int-cast` and `-Werror=int-to-pointer-cast` for the game translation units.
- **Struct layout & pointer-width adaptation:** Structs containing pointers or `long` fields were audited across translation units for both LP64 (macOS, Linux) and LLP64 (Windows x64) to eliminate cross-TU layout divergences, detached interior global offsets, and 32-bit stride assumptions.
- **Sanitizer & Debug hardening:** Debug builds are tested with Clang's **AddressSanitizer (ASan)** and **UndefinedBehaviorSanitizer (UBSan)** on macOS (`./scripts/build_macos.sh --debug --test`), alongside Windows Debug builds (`./scripts/build_windows.ps1 -Configuration Debug -Test`, with ASan input-test coverage) and headless Linux x64 CI checks to catch out-of-bounds accesses, uninitialized reads, and alignment issues.

### 3.2 Portable C++ & SDL3 Platform Layer (`src/platform/`)
- **x86 Assembly Replacement (`asm_compat/`):** All 25 x86 `.s` rasterization and monochrome routines used by the game were replaced with portable C++ implementations verified by unit tests (`tests/test_asm_compat.cpp`).
- **Video (`sdl_video.cpp`):** Replaces DirectDraw with an SDL3 8-bit palettized framebuffer presented on GPU (Metal on macOS, Direct3D 11 on Windows; SDL dummy driver for headless Linux testing) with aspect-preserved 4:3 HiDPI scaling.
- **Input (`sdl_input.cpp`):** Replaces DirectInput/Win32 window messages with SDL3 mouse/keyboard translation and software cursor compositing.
- **Audio (`sdl_audio.cpp`):** Replaces Miles Sound System (`MSS32.DLL`) and WinMM Redbook CD audio with a real-time SDL3 software mixer and `libvorbisfile` OGG streaming.
- **Video Playback (`sdl_smacker.cpp` + `third_party/libsmacker/`):** Replaces `SMACKW32.DLL` with a standalone vendored C `libsmacker` decoder (zero FFmpeg dependency).
- **Networking (`sdl_net_dp.cpp`, `mp_menu.cpp`):** Replaces legacy DirectPlay/ANet with Direct-IP TCP lockstep networking via `SDL3_net` and optional UPnP (`miniupnpc`).
- **Case-Insensitive VFS (`vfs.cpp`):** Maps original Windows backslash and case-insensitive paths cleanly across macOS, Windows, and case-sensitive Linux filesystems, separating read-only game assets from writable per-platform user profiles.

### 3.3 Native Engine Data

The build uses ordinary C++ definitions. Shared literals and constants live in `src/game/native_strings.cpp` and `native_constants.cpp`. Subsystems own records whose sizes depend on native pointer widths. The shell, building and network code share views of contiguous storage, with size and offset checks in `native_state.cpp`. Call sites now use canonical function names directly.

`native_movement.cpp` computes the direction table by rounding single-precision cosine samples to six decimal places. It builds six movement curves from offsets and headings. `native_shadows.cpp` reconstructs both visibility sweeps from grid steps at compile time. The compatibility test checks fingerprints of every angle, movement sample, shadow span and cell index. The palette routines fill aligned buffers from the selected tileset at runtime.

The legacy widget constructors use class identities. The native configuration parser deletes malformed nodes directly. No Windows function addresses are embedded in these identities. The separate platform compatibility layer still contains architecture-specific stubs and some hand-written aliases.

---

## 4. Automated Parity Testing & Human Verification

### Automated Verification
During development of the port, automated test harnesses verified:
- **Differential parity against the retail GOG binary** across all 24 campaign missions (Freedom Guard, Imperium, and *Rise of the Shadowhand*).
- **End-to-end gameplay soaks:** Base building, harvesting, unit production, combat, abilities, victory/defeat conditions, and post-mission debrief.
- **Shell & UI coverage:** Redwin menus, Instant Action skirmish setup, custom missions, in-game menu, and Save/Load roundtrips.
- **Audio, FMV & Multiplayer:** Digital SFX mixing, Redbook OGG playback, Smacker frame/audio decoding, and multi-process Direct-IP lockstep synchronization.

### Human Verification & Iterative Improvement
Automated tests alone cannot catch everything a player notices. Every major area of *Dark Reign Modernized* has been directly playtested, inspected, and improved by a human:
- Playing through campaign missions, Instant Action skirmishes, and custom mods (including `--original` base-game mode) to spot subtle 64-bit (LP64/LLP64) gameplay regressions, UI layout glitches, or audio/video pacing bugs.
- Refining desktop UX across macOS and Windows: HiDPI 4:3 letterboxing, live window resize, fullscreen toggling (`Alt+Enter`, plus `Cmd+Enter` on macOS), `Pause/Break` handling, clean `Cmd+Q` exit on macOS, GOG folder auto-detection and native folder pickers, macOS `.app`/`.dmg` bundling, and Windows Setup/ZIP packaging.
- Improving multiplayer usability: TCP `NODELAY`, background I/O threading, live RTT auto-interval tuning, slowdown recovery, and clean disconnect handling.

### Ongoing Improvements & Contributions
This repository is intended as a clean, maintainable home for ongoing human-guided improvements and bug fixes across macOS, Windows, and Linux. If you find a gameplay discrepancy compared to the retail GOG release, please open an issue with the mission/map name, reproduction steps, and `tactics.log`.
