# Windows port plan

Target native Windows x64 first. Keep one engine, the existing SDL3 front end and the macOS build. The first playable milestone is a single-player build that runs both editions from an installed game directory. Ship a per-user installer after testing the same staged files as a ZIP. Track Windows ARM64 separately until there is hardware to validate it.

## Shared architecture and delivery checklist

Use one source list and dependency graph for macOS, Windows and Linux. Keep platform choices at the edge of the engine. SDL3 owns presentation, input, audio and dialogs. Share C++20 path handling, asset validation, user overlays and network protocol code. Restrict OS adapters to facilities such as registry discovery, special directories and socket operations without portable equivalents. Separate compiler flags, object format, CPU and data model checks. Prefer replacing a nonportable implementation for every target over adding another copy.

Track validation independently from implementation. Use the same synthetic fixtures on every OS and keep installed-data runs local.

- [x] Inspect GOG layout and document architecture
- [ ] Establish reproducible native build and ABI tests
- [ ] Link engine and pass asset-free tests in Debug and Release
- [ ] Validate shared paths, discovery and write isolation
- [ ] Exercise both editions, campaigns, skirmishes, media, input and save/load
- [ ] Validate multiplayer and compare simulation state
- [ ] Stage, audit and test ZIP and installer through upgrade and uninstall
- [ ] Run cross-platform CI and record remaining hardware validation

## What players should experience

1. Run Setup, accept the default location under `%LOCALAPPDATA%\Programs\Dark Reign Modernized`, and launch from Start. No administrator access, developer tools or GOG Galaxy session should be needed.
2. If a valid GOG installation is detected, show its path and offer **Use this folder**, **Browse…** and **Quit**. Otherwise open the existing SDL folder picker with instructions for installed GOG or CD files. Accept the root or its `app\` child. Explain which required files are missing and allow retry.
3. Use the selected files in place. Save the validated path in `%LOCALAPPDATA%\DarkReignModernized\data_dir.txt`. Keep saves, configuration overrides and logs under the same user root. If the installation moves, prompt again. Provide a **Change game folder** shortcut using a proposed `--choose-data-dir` flag. Cancel preserves the previous selection.
4. Detect the expansion automatically, retain `--original`, and offer a base-game Start shortcut for combined installs. Make clear that uninstalling GOG removes access to its data. Users wanting an independent copy can put their own data under the user root's `data\` folder. Defer offline installer extraction.

The installer should never need access to game files. A second Windows account, a moved library and a fresh install all use the same first-run flow.

## Build and validation sequence

### 1. Prove the toolchain and binary layout first

- Start with [MSYS2 CLANG64](https://www.msys2.org/docs/environments/), CMake, Ninja and pkgconf. Clang fits the existing forced includes, compiler flags and GNU assembly syntax. Windows still changes the object format and data model. Keep the build native and verify that the output runs outside the MSYS2 shell. On this x64 host, winget is present but CMake, Ninja, Clang and MSVC were unavailable on the current PATH.
- Add a Windows preset and `scripts/build_windows.ps1 -Test`. Resolve SDL3, Vorbis/Vorbisfile and Ogg in one toolchain prefix. Record versions and use pinned source builds for missing dependencies. Make SDL3_net and miniupnpc conditional on multiplayer, enabled by default on macOS. Keep the vendored Smacker decoder. Apply compiler flags per target and compiler, including the existing pointer diagnostics and zero initialization.
- Build `test_asm_compat`, then compile representative game objects and a small link test for a forwarded function, a class method and an interior data alias. Capture all remaining compile errors by category before editing hundreds of translation units. Run the same layout checks on macOS.
- Separate 64-bit pointers from the LP64 assumption in CMake, `port_compat.h` and `dr_types.h`. Windows x64 uses LLP64, with 32-bit `long` and 64-bit pointers. Audit existing `DR_PORT_LP64` branches by meaning. Use `dr_iptr` and `dr_uptr` for addresses, fixed widths for serialized fields and direct null checks for cases like `ai_part_into_team.cpp`. Check format strings, variadic calls, struct offsets and strides shared across files. Avoid global replacements of `long`.

**Exit test** — A native x64 test executable runs from PowerShell, layout and alias tests pass, and the remaining errors are reproducible from a clean checkout.

### 2. Link the single-player engine

- Isolate the legacy headers in `src/platform/win32_shims`. They include `windows.h`, `io.h` and `direct.h` and can shadow real SDK and CRT headers. Give legacy includes explicit names and prefix emulated symbols where they collide with system imports. Compile Windows host helpers separately without the forced compatibility header or shim include directory.
- Inventory the 106 globals in `platform_cpp_stubs.S`. Replace Apple ARM64 branches with correctly typed C++ forwarding functions and definitions where possible. Preserve variadic forwarding and audit dummy RTTI and constructor/destructor symbols against actual linker references. Keep any residual ABI-specific assembly target-local. Verify the linker map and fail tests if an unexpected placeholder is reached.
- Replace Mach-O aliases in `lp64_data_tables.cpp` with shared storage and typed accessors or tested COFF aliases. Preserve addresses, including `apEntries_0x08` at byte offset 16. A pointer variable in place of an array symbol changes what callers read.
- Port pthread locks, file mapping and handle lifetimes in `win32_compat.cpp`, POSIX diagnostics in `darkreign_main.cpp` and Unix-only test fixtures. Use recursive locks where required. Keep the multiplayer menu disabled with a clear explanation until transport support lands. Reject multiplayer CLI options explicitly in that build.

**Exit test** — Link the full executable, run `--help`, and pass all six existing CTest targets without retail data. Keep macOS release and sanitizer tests green.

### 3. Load real data without modifying it

- Share default user-root resolution between startup and `vfs.cpp`. Use the Windows LocalAppData known folder, Unicode-safe arguments and file operations, and UTF-8 for the saved path. Preserve `--user-dir`. Handle drive roots, UNC paths, separators, spaces, mixed case and long paths. Check legacy 260-byte buffers before copying and report unsupported lengths clearly.
- Resolve an explicit `--data-dir` first and report invalid input directly. Otherwise try `DARKREIGN_DATA_DIR`, saved selection, user data directory, then a confirmed GOG suggestion or manual browse. Keep automated headless runs dialog-free. Validate `TACTICS.CFG` and `dark\PACKMAN.CFG`. Require both `dark\PackmnEx.cfg` and `dark\deftxtEx\` for expansion mode. Music is optional.
- Remove the Windows dependency on changing the working directory to the retail folder. Audit direct file opens, writes, renames and deletes outside the VFS. Resolve user overrides ahead of retail reads and confine writes to the user root. Load DLLs from the staged application or system locations. This GOG installation contains its own legacy DLLs alongside the data.
- Reuse `SDL_ShowOpenFolderDialog` and the saved-path logic in `darkreign_main.cpp`. Query the 32-bit registry view of `HKLM\SOFTWARE\GOG.com\Games\1207658904` for `path`. Fall back to the uninstall key `1207658904_is1` and `InstallLocation`. Both entries were verified on this machine. Treat them as suggestions and validate every candidate.

**Local acceptance test** — The combined install at `C:\Program Files (x86)\GOG Galaxy\Games\Dark Reign` has both manifests, `deftxtex` and OGG tracks. The following is a proposed smoke test after the build exists. Run it from the repo root with the staged executable, with a timeout per process.

```powershell
$game = 'C:\Program Files (x86)\GOG Galaxy\Games\Dark Reign'
$exe = '.\build\windows-x64\darkreign.exe'
foreach ($edition in 'original', 'expansion') {
    $profileDir = Join-Path $env:TEMP ("dr-$edition-" + [guid]::NewGuid())
    $options = @('--data-dir', $game, '--user-dir', $profileDir,
                 '--headless', '--max-ticks', '300', '-launch=single', '-map=Burn')
    if ($edition -eq 'original') { $options += '--original' }
    & $exe @options
    if ($LASTEXITCODE -ne 0) { throw "$edition failed with $LASTEXITCODE" }
}
```

Check logs for the selected edition, map load and actual tick count. Compare the game directory before and after. Exercise the existing gameplay tests with suitable maps and tick budgets, save and reload in each edition, and compare simulation results with macOS before claiming cross-platform save compatibility. Manually test intro video, menus, campaign, skirmish, audio with and without music, high DPI, mouse capture, Alt+Enter, task switching and clean exit.

### 4. Restore direct-IP multiplayer

`sdl_net_dp.cpp` uses SDL3_net for name resolution but also calls POSIX sockets, `poll`, a wake pipe and `getifaddrs`. Keep packet encoding and lockstep logic shared. Isolate Winsock startup, socket-sized handles, nonblocking errors, polling, worker wakeup, shutdown and adapter enumeration behind a small interface. Test loopback with two profiles first, then Windows-to-macOS orders and simulation checksums, disconnects, reconnect attempts and shutdown. Test optional UPnP separately. Keep the single-player preview clearly labelled until this passes.

### 5. Package and release

- Use CMake install rules to stage only the executable, required non-system runtime DLLs, notices and a short setup guide. Include libsmacker distribution materials and check dependency licensing before publication. Reject unexpected files, retail icons, game assets, profiles, logs and build-machine paths. Build both artifacts from that clean directory.
- Smoke-test a ZIP first. Wrap the identical payload with Inno Setup for a per-user install, Start shortcuts, stable upgrade identity and uninstaller. Use a GUI entry point for Explorer launches with useful error dialogs and logs. Preserve CLI exit codes and wait for completion in automated tests. Sign release binaries and Setup when credentials are available.
- Run Windows CI with synthetic fixtures and all CTests alongside macOS checks. Keep real-data tests local and opt-in. Test Setup in a clean standard-user Windows VM without MSYS2 or Galaxy, then on this host with GOG. Cover first launch, cancellation, invalid and moved folders, Unicode paths, relaunch, upgrade and uninstall. Verify that user saves and the original GOG tree survive unchanged.
