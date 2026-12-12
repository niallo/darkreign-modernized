# Windows x64 port

The Windows x64 (`x86_64`) preview runs natively with SDL3 and Direct3D 11, and shares the simulation, saves, and SDL3 runtime with [macOS (Apple Silicon)](setup.md#macos-apple-silicon) and [Linux x64](linux.md). The installer and portable ZIP are unsigned. Windows ARM64 remains untested.

## Install and play

1. Run `DarkReign-Modernized-Windows-x64-Setup.exe` or extract the entire ZIP to a new directory and run `darkreign.exe`. Setup installs per user under `%LOCALAPPDATA%\Programs\Dark Reign Modernized` by default.
2. On **Find your game files**, confirm the remembered or detected GOG folder, or browse to your installed GOG or CD copy containing `TACTICS.CFG` and `dark\PACKMAN.CFG`. A parent with an `app` child works too. Setup shows the detected edition, offers a desktop shortcut and remembers the selection even if you skip playing at the end. The ZIP asks on first launch if needed. Keep the selected folder available. Neither package contains retail files or extracts raw CDs or GOG installers.
3. Combined installations start Rise of the Shadowhand. Use **Original Game** in Start or pass `--original` to play the base game. **Alt+Enter** toggles fullscreen. **Pause/Break** pauses and resumes a match.
4. Use **Change Game Folder** or `--choose-data-dir` to replace a remembered location. The ZIP and Setup share `%LOCALAPPDATA%\DarkReignModernized` for saves, settings, logs and `data_dir.txt`. Uninstall preserves this folder. Back it up before testing a different build. A separate `--user-dir` creates an isolated profile.

### Save and resume

During a match, open **Menu > Load/Save Game**. Click the name field, edit it, press Enter and click **Save**. To resume later, start the same edition and choose **Single Player > Load Saved Game**. This includes Instant Action saves. To keep campaign progress after victory, continue through the debrief, then choose **Load/Save > Save Game** on the mission selection screen. Load that slot to return to the unlocked missions. Use matching builds and game data. Keep backups before switching versions.

The engine stages writes beside the destination and replaces the slot only after writing and closing the file successfully. The menu and loader share header and snapshot checks. A damaged slot may be absent from the list. Keep the original file if you need to recover it.

Version 3 records changes to the local production queue, including pause, resume and removal. Version 2 introduced timed single-player orders but omitted direct edits to that queue. A normal load recreates the map, roster, AI and production queues by advancing the simulation to the saved tick, then applies the snapshot. Unit selections are stored by ID. Load time grows with the length of the match. The reader accepts versions 1 and 2 with their original limitations. Version 1 can lose units built after the start. Version 2 can lose queued production. Use a current build on each computer for version 3 saves. Retail saves and multiplayer match resumption are unsupported. Saves are limited to 16 MiB of snapshot data and two million replay ticks.

## Build from source

Install [MSYS2](https://www.msys2.org/) and update it with `pacman -Syu`, reopening the shell if prompted. In **CLANG64** run

```sh
pacman -S --needed mingw-w64-clang-x86_64-{clang,llvm,cmake,ninja,pkgconf,sdl3,sdl3-net,libvorbis,miniupnpc}
```

Use PowerShell from the checkout root. The wrapper temporarily adds the native toolchain to PATH. Supply `-Prefix` for a location other than `C:\msys64\clang64`.

```powershell
./scripts/build_windows.ps1 -Test
./scripts/build_windows.ps1 -Configuration Debug -Test
```

The executables are under `build/win-release` and `build/win-debug`. Use `-TestsOnly` for a faster check of the compatibility and SDL targets. A development executable needs the toolchain DLLs on PATH. The following optional tests use Python 3 and the English combined GOG installation. Adjust the game path as needed.

```powershell
$game = 'C:\Program Files (x86)\GOG Galaxy\Games\Dark Reign'
./scripts/build_windows.ps1 -Test -MediaDir $game
$env:Path = "C:\msys64\clang64\bin;$env:Path"
./build/win-release/test_sdl_ux.exe --display
python scripts/test_gameplay.py build/win-release/darkreign.exe $game --output build --multiplayer
```

`--display` opens a real window, switches fullscreen twice and hides and restores the window during a simulated drag. Click the test window if Windows starts it in the background. It allows 30 seconds for focus. The Python runner creates fresh profiles, logs, screenshots and state dumps under its output directory. Keep them private. Omit `--multiplayer` to skip the TCP listener. The two local players use port 29674 by default. The test host passes `--mp-loopback` to listen only on 127.0.0.1 and disable UPnP. Regular hosts can receive a firewall prompt. The campaign scripts depend on English GOG menu positions and movie lengths. Burn is a scripted mission with enemy mineral harvesters. The water collection test uses Instant Action on 2ALASKA and waits for the AI to train a transporter.

For distribution install [Inno Setup 6](https://jrsoftware.org/isinfo.php) for the current user and run

```powershell
./scripts/package_windows.ps1 -Version 0.1.5
```

Use `-Compiler` to specify a different ISCC.exe path or `-ZipOnly` to omit Setup. CMake stages a fresh allowlisted tree. The wrapper copies runtime DLLs and license notices, audits imports and local paths, then builds both packages from that tree under `build/dist`. The vendored Smacker decoder ships as a replaceable DLL with its C source and license. Never stage a profile, a local macOS app with embedded assets or a GOG directory. This host used Clang 23.1.7, CMake 4.5.1, SDL 3.4.22, SDL_net 3.2.0, libvorbis 1.3.7, libogg 1.3.6, miniupnpc 2.3.5 and Inno Setup 6.7.3. The build uses rolling MSYS2 packages. Record versions with `pacman -Q` when qualifying releases.

### Publish Windows and macOS installers

Push a version tag such as `v1.2.3` or `1.2.3` on the release commit. The **Native engine** workflow builds both installers with version `1.2.3` and waits for the Windows, macOS and Linux checks. It then creates a GitHub release with generated notes or attaches both installers to the existing release for that tag. Rerunning the workflow replaces both assets.

The release includes `DarkReign-Modernized-Windows-x64-Setup.exe` and [`DarkReign-Modernized-macOS-arm64.dmg`](setup.md#macos-apple-silicon). Branch and pull request builds keep both installers as workflow artifacts. Prerelease tags such as `v1.2.3-rc1` do not trigger publication.

### Repeat the install test

For unattended setup, pass `/VERYSILENT /GAMEDIR="C:\Games\Dark Reign"` to validate and remember an installation. Omitting `/GAMEDIR` in silent mode preserves the current selection. Silent setup skips the desktop shortcut.

Run `python scripts/test_windows_package.py --zip-only` to extract the ZIP, launch the game with only Windows directories on PATH and check the missing-data diagnostic. This is the asset-free Windows Release CI check.

On a test account with no existing Modernized installation, run the following from the source checkout after packaging. The script runs local installers silently and checks creation and removal of the Start menu shortcuts. It extracts the ZIP, installs into a unique directory under `build`, upgrades, restores a save in a separate Unicode profile, uninstalls the test application and compares the game data inventory. It uses `--data-dir <path> --remember-data-dir` to persist a validated location, checks that an invalid selection leaves it intact and verifies the installer rejects a synthetic game directory. The test opens all three installed shortcuts through the Windows shell using an isolated profile. It temporarily copies the data under `build`, moves the copy to a Unicode folder, checks missing-data handling, remembers the new path and loads the same save. The Change Game Folder shortcut is checked headlessly for bypass of the saved selection. Test the interactive picker separately.

```powershell
python scripts/test_windows_package.py $game --previous build/previous-setup.exe
```

Add `--display` to repeat filename editing, saving and loading in two visible game windows after the upgrade. The game flag `--show-window` enables rendering for scripted input. Supply your own earlier locally built Setup path or omit `--previous` to reinstall the current version. The test refuses to proceed if it finds an existing installation registered under the same AppId.

### Compare two native builds

Run the gameplay script once on each platform with the same combined game data. Copy the two `save-*/quick.sav` files, `menu/save/darkx.sav` and `production/save/darkx.sav` privately, preserving their directory names. Add `--compare-saves <other-run-directory>` on each side. This checks exact bytes at tick 100, loads the other platform's save into a fresh run and checks the checksum, restored unit and building counts, and continued simulation to tick 600. The second comparison uses a player move, 15,000 starting credits and disabled fog. It reloads the other build's tick 9,240 save from the main menu and compares the resulting tick 10,100 save byte for byte with uninterrupted play. The production case builds a headquarters, queues construction rigs, pauses and resumes production, saves at tick 1,660 and compares uninterrupted and restored saves at tick 5,000. A separate test damages a copy and checks that the game rejects it without leaving the match.

For a mixed match, start each executable with its own data and profile plus `--headless --max-ticks 350 --mp-test-orders --mp-no-upnp --mp-port 29777`. On the host add `--mp-host --mp-wait-peers 2 --mp-dump-state host.json`. On the client add `--mp-join <host-address>:29777 --mp-dump-state client.json`. Compare the resulting JSON after removing only `viewTeam` (0 for host and 1 for client). Require tick 350, order mask 7, zero reported desyncs and matching teams. Check both logs for clean exit and resolver thread warnings.

## Shared architecture

- **Build and ABI.** One CMake graph uses Clang, C++20, SDL3, SDL3_net, Vorbis/Ogg, miniupnpc and the vendored decoder. `dr_native_layout` requires 64-bit pointers. The historical `DR_PORT_LP64` macro selects the wide pointer layouts on both LP64 and LLP64. Use `dr_iptr` and `dr_uptr` for addresses, and fixed-width fields for serialized values. Windows x64 has 32-bit `long`. Layout checks guard sensitive offsets, including the parser and transporter animation fields.
- **Legacy interfaces.** Explicit compatibility headers separate reconstructed Win32 names from real SDK imports. Host path and network objects compile without the forced game header. Raster and monochrome routines use portable C++. `platform_cpp_stubs.S` retains legacy C++ symbols, placeholder entries and variadic tail jumps. CPU selection controls the instructions and the compiler label prefix controls symbol decoration. Shared data aliases in `lp64_data_tables.cpp` refer to storage at byte offsets. Preserve those addresses when replacing stubs with typed definitions.
- **Assets and profiles.** `host_paths.cpp` supplies Windows known folders and registry discovery, the macOS Application Support path and Linux XDG defaults. `game_paths.cpp` validates, canonicalizes and remembers installations. Startup checks explicit `--data-dir`, the environment, saved selection, profile data, bundle resources and working directory. With no valid candidate, interactive startup offers GOG detection and SDL's native picker. Headless startup fails without prompting. The VFS checks profile overrides first, resolves legacy separators and case, and confines writes to the profile. Legacy relative I/O runs from the profile. Users can keep their own copy under `data` within that profile.
- **Runtime.** SDL and game code exchange a single 40-byte native input event defined in `pending_event.h`. Pause arrives as one scan code on all hosts. The native builds use the same SDL renderer, input dispatch, software mixer, FMV playback, game simulation, save code and network protocol. `socket_host.h` adapts handle sizes, errors and polling to POSIX or Winsock. A loopback datagram wakes the shared worker. SDL3_net supplies local addresses. Avoid per-platform changes to simulation or packet layout.
- **Platform coverage.** See the [Linux guide](linux.md) for headless builds and remaining desktop checks. Windows ARM64 still needs native dependencies, a matching installer and device testing. On Apple Silicon, assembly macros use `%%` between statements because the Darwin arm64 assembler treats a semicolon as a comment.

## Validation checklist

- [x] Windows CLANG64 Debug and Release builds. Seven synthetic tests plus optional Smacker and Redbook tests in each configuration.
- [x] Base-only fixture with no expansion manifest, definitions or soundtrack. Unicode installation under an `app` child. Headless detection of moved data and recovery via `DARKREIGN_DATA_DIR`. Rejected nested profile and dump paths before creating files.
- [x] Original and expansion save/load with matching checksums. Campaign menu navigation, briefing playback and mission screenshots in both editions. Building, ability and Instant Action AI checks.
- [x] Headless Linux x64 build on case-sensitive storage with XDG profile handling. All nine CTests passed. Windows and Linux produced identical saves and loaded each other's saves for both editions.
- [x] Typed a save name through the game UI and confirmed overwriting a test file. Tested real menu saves and loads in both campaigns. Verified 108 installed maps in Instant Action, switched to 2AMAZON and restored a custom match with 47 units and 18 buildings. Windows and Linux emitted identical campaign and skirmish saves for the scripted cases.
- [x] Passed all 22 installed-data checks with Windows Debug, staged Windows Release and Linux x64, including corrupt-save rejection and exchanging custom Instant Action saves. After upgrading, the installed Windows application saved and restored 62 units and 81 buildings in separate visible processes with a Unicode profile.
- [x] Rejected six corrupted or incomplete snapshots. Skipped a truncated slot placed first in the load menu. A read-only overwrite failed cleanly and the original save remained playable. Created saves in 0.1.0, 0.1.1, 0.1.2 and 0.1.3 and restored each after upgrading to 0.1.4.
- [x] Verified the targets, arguments and launches of all three Start menu links. Recovered from a moved data directory and restored 62 units and 81 buildings through Original Game. Windows Release CI builds the portable ZIP, checks runtime imports and launches the extracted executable without retail assets.
- [x] Replayed a longer skirmish at tick 41,240 with 88 units and 21 buildings. The next save at tick 42,100 matched uninterrupted play byte for byte. Repeated with headquarters construction, queued production, pause, resume and movement. Restored 101 units and 22 buildings at tick 41,240 and matched the uninterrupted save at tick 43,200.
- [x] Ran the staged Windows build with `--ai-campaign` for 60,000 ticks after entering each campaign through its menu. Both sessions captured frames at ticks 15,000 and 45,000 and exited cleanly. Neither reported a mission win.
- [x] Tested a victory with a shortened SH1 objective. The gameplay suite moves the extraction zone in a temporary profile using the English GOG scenario. The normal objective script, victory dialog, debrief and save menu unlock The Betrayal on relaunch. Windows Release and Linux produced byte-identical progress and SH2 files. This test does not establish a win on the unmodified map.
- [x] Ran the unmodified second expansion mission for 30,000 ticks and exited cleanly. In a separate test, loaded all 194 units and 209 buildings from tick 850 through the menu and matched uninterrupted play byte for byte at tick 1,800.
- [x] Won the original Imperium mission Raid on Alcine with unmodified English GOG data. The test builds both required structures and completes the mission through the game UI. It checks the mission win flag, Imperium completion mask and unlock of the next mission. Restarting from the tick 10,900 checkpoint reproduces the tick 11,196 victory save byte for byte. Windows Release and Linux x64 also produced identical checkpoint files, victory saves and victory and debrief screenshots.
- [ ] Play further missions in both campaigns, including an unmodified SH1 victory. Check long-session replay performance on lower-spec hardware.
- [x] Six Linux-hosted matches with a Windows client. State dumps agreed after removing the local viewpoint at tick 350, with zero reported desyncs. The transport test passed 20 consecutive runs on each OS, including reconnect, host loss and reinitialization. This covers reconnecting to the transport before play, not resuming a dropped match.
- [x] Windows host/client loopback with orders from both teams, matching team dumps and zero reported desyncs at tick 350.
- [x] Native Direct3D 11 window resize, logical mouse mapping and fullscreen round trip at 100% scaling. The SDL dummy renderer exercises pillarboxing, letterboxing and double resolution. Windows Debug and Release also passed logical resolution changes while fullscreen and a native window hide during a simulated drag. The input test passed with AddressSanitizer on Windows. Injected SDL focus loss and regain while holding Shift and the left mouse button, then verified that neither remained pressed.
- [x] Verified that a drag with 256 motion events delivers exactly one release, including when focus is lost before button-up. Pause key repeat generated a single queue event. In Instant Action, Pause held the game at tick 596 for 200 rendered frames and play resumed to tick 916.
- [x] GOG registry suggestion shown, profile separation and Unicode save paths. ZIP run with only Windows directories on PATH. Silent per-user Setup upgrade from 0.1.0, 0.1.1, 0.1.2 and 0.1.3 to 0.1.4, installed payload compared byte-for-byte with the ZIP, saved location read on relaunch, save restored and preserved after uninstall. Verified 1,491 GOG files by hash, size and modification time.
- [x] On the development PC, opened the native picker, cancelled and retried, rejected an invalid subfolder and selected GOG data. Verified Alt+Enter, FMV audio, music and a unit voice during Instant Action.
- [ ] Repeat on a clean standard-user PC without developer tools. Check moved installations, shortcut launch, remembered selection, mouse capture, task switching and mixed-DPI monitors.
- [x] On Apple Silicon, both Release and sanitizer Debug passed all nine tests with media. The Release gameplay suite passed all 20 checks including loopback. Burn screenshots at tick 50 matched the pre-port macOS build in both editions.
- [ ] Compare macOS performance, exchange saves with Apple Silicon and test Windows-to-Mac play. Verify optional router mapping on an authorized network.
- [ ] Review release licensing, sign with release credentials and repeat the package checks on the signed artifacts before publication.
