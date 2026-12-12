"""Smoke-test local Windows packages on an account without an existing install."""
import argparse
import hashlib
import os
from pathlib import Path
import subprocess
import tempfile
import winreg
import zipfile


def require(value, detail):
    if not value:
        raise RuntimeError(detail)


def check_account():
    key = (r"Software\Microsoft\Windows\CurrentVersion\Uninstall"
           r"\{D6CC8B6E-DF41-4732-825B-03C598482977}_is1")
    for root in (winreg.HKEY_CURRENT_USER, winreg.HKEY_LOCAL_MACHINE):
        for view in (winreg.KEY_WOW64_32KEY, winreg.KEY_WOW64_64KEY):
            try:
                with winreg.OpenKey(root, key, 0, winreg.KEY_READ | view):
                    raise RuntimeError("Existing Modernized installation. Use a clean test account.")
            except FileNotFoundError:
                pass


def inventory(root):
    return {p.relative_to(root): (p.stat().st_size, p.stat().st_mtime_ns,
                                 hashlib.sha256(p.read_bytes()).digest())
            for p in root.rglob("*") if p.is_file()}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("data", type=Path, help="Combined GOG installation")
    parser.add_argument("--previous", type=Path, help="Previous locally built installer for upgrade testing")
    parser.add_argument("--display", action="store_true", help="Exercise menu save and load in visible windows")
    args = parser.parse_args()
    check_account()
    data = args.data.resolve(strict=True)
    build = Path(__file__).resolve().parents[1] / "build"
    require(data != build and data not in build.parents, "Build outside the retail installation")
    stem = "DarkReign-Modernized-Windows-x64"
    setup = (build / "dist" / (stem + "-Setup.exe")).resolve(strict=True)
    previous = args.previous.resolve(strict=True) if args.previous else setup
    before = inventory(data)
    require(before, "Empty game directory")
    work = Path(tempfile.mkdtemp(prefix="install test ", dir=build))
    print(f"Logs in {work}", flush=True)
    installed, portable = work / "Application", work / "Portable"
    profile = work / "Profil\u00e9 \u65e5\u672c"
    profile.mkdir()
    system = Path(os.environ["SystemRoot"])
    env = dict(os.environ, PATH=os.pathsep.join(map(str, [system / "System32", system])))
    env.pop("DARKREIGN_DATA_DIR", None)

    def run(label, exe, flags, expected=0):
        log = work / (label + ".log")
        with log.open("wb") as stream:
            result = subprocess.run([exe, *flags], cwd=work, env=env, stdout=stream,
                                    stderr=stream, timeout=90)
            require(result.returncode == expected, f"{label}: exit {result.returncode}, see {log}")
        return log.read_text(encoding="utf-8", errors="replace")

    retail_hashes = {record[2] for record in before.values()}
    with zipfile.ZipFile(build / "dist" / (stem + ".zip")) as archive:
        for name in archive.namelist():
            require(hashlib.sha256(archive.read(name)).digest() not in retail_hashes,
                    f"Retail file in package: {name}")
        archive.extractall(portable)

    quiet = ["/VERYSILENT", "/SUPPRESSMSGBOXES", "/NORESTART"]
    fixture = work / "Mock retail"
    (fixture / "dark").mkdir(parents=True)
    (fixture / "TACTICS.CFG").touch()
    (fixture / "dark" / "PACKMAN.CFG").touch()
    original = inventory(fixture)
    guard_log = work / "guard.log"
    run("guard-setup", setup, [*quiet, "/NOICONS", "/LOG=" + str(guard_log),
                               "/DIR=" + str(fixture / "dark" / "nested")], expected=7)
    require("Choose a separate installation folder" in guard_log.read_text(errors="replace")
            and original == inventory(fixture), "Retail destination guard failed")
    group = Path(os.environ["APPDATA"]) / "Microsoft/Windows/Start Menu/Programs" / "Dark Reign Modernized"
    require(not group.exists(), "Test shortcut group already exists")
    install = [*quiet, "/DIR=" + str(installed)]
    play = ["--headless", "--user-dir", profile, "--turbo", "--max-ticks", "300",
            "-launch=single", "-map=Burn"]
    save = profile / "test.sav"
    try:
        log = run("portable", portable / "darkreign.exe",
                  [*play, "--data-dir", data, "--remember-data-dir", "--original", "--script-input", "tick:100:save:test.sav"])
        require("edition=original" in log and "saved tick=100" in log, log)
        saved = save.read_bytes()
        selection = profile / "data_dir.txt"
        require(Path(selection.read_text(encoding="utf-8").strip()).samefile(data), "Wrong data root")
        remembered = selection.read_bytes()
        run("invalid", portable / "darkreign.exe",
            [*play, "--data-dir", work, "--remember-data-dir"], expected=2)
        require(selection.read_bytes() == remembered, "Invalid folder replaced the last selection")
        # Simulate a failed overwrite of a real, existing slot. A failed
        # rename must preserve the old bytes and leave no staging directory.
        save.chmod(0o444)
        try:
            log = run("locked", portable / "darkreign.exe",
                      [*play, "--original", "--script-input", "tick:160:save:test.sav;tick:200:load:test.sav"])
            require("save(test.sav) -> 0" in log and "saved tick=160" not in log and
                    "restored tick=100" in log and save.read_bytes() == saved, log)
            require(not list(profile.glob(".staging-*")), "Temporary files after failed overwrite")
        finally:
            save.chmod(0o600)
        run("install", previous, install)
        log = run("before-upgrade", installed / "darkreign.exe",
                  [*play, "--data-dir", data, "--script-input", "tick:140:save:previous.sav"])
        require("saved tick=140" in log, log)
        old_slot = profile / "previous.sav"
        previous_bytes = old_slot.read_bytes()
        require(save.read_bytes() == saved, "Save changed on install")
        run("upgrade", setup, [*install, "/LOG=" + str(work / "upgrade-detail.log")])
        # Resolve the actual shell links, including edition/picker switches.
        powershell = system / "System32/WindowsPowerShell/v1.0/powershell.exe"
        check_links = """
            $ErrorActionPreference = 'Stop'
            $shell = New-Object -ComObject WScript.Shell
            $expected = @{
                'Dark Reign Modernized' = ''
                'Original Game' = '--original'
                'Change Game Folder' = '--choose-data-dir'
            }
            foreach ($name in $expected.Keys) {
                $path = Join-Path $env:TEST_GROUP ($name + '.lnk')
                if (!(Test-Path -LiteralPath $path)) { throw "Missing shortcut $name" }
                $link = $shell.CreateShortcut($path)
                if ($link.TargetPath -ne $env:TEST_EXE -or $link.Arguments -cne $expected[$name]) {
                    throw "Incorrect shortcut $name"
                }
            }
        """
        subprocess.run([powershell, "-NoProfile", "-NonInteractive", "-Command", check_links],
                       env=dict(env, TEST_GROUP=str(group), TEST_EXE=str(installed / "darkreign.exe")),
                       timeout=30, check=True)
        for file in portable.rglob("*"):
            if file.is_file():
                require(file.read_bytes() == (installed / file.relative_to(portable)).read_bytes(),
                        f"Installer payload differs: {file}")
        log = run("expansion", installed / "darkreign.exe",
                  [*play, "--script-input", "tick:200:load:previous.sav"])
        require("restored tick=140" in log and old_slot.read_bytes() == previous_bytes, log)
        require("edition=expansion" in log and "g_gameTick=300" in log, log)
        log = run("restore", installed / "darkreign.exe",
                  [*play, "--original", "--script-input", "tick:150:load:test.sav"])
        require("restored tick=100" in log and "g_gameTick=300" in log, log)
        if args.display:
            window = ["--show-window", "--max-ticks", "3000", "--user-dir", profile,
                      "-launch=single", "-map=Burn", "--script-input"]
            panel = ("flip:130:mousedown:605,17;flip:133:mouseup:605,17;"
                     "flip:175:mousedown:551,216;flip:178:mouseup:551,216;")
            write = ("flip:210:mousedown:364,82;flip:213:mouseup:364,82;"
                     "flip:230:key:p;flip:236:key:o;flip:242:key:r;flip:248:key:t;flip:254:key:enter;"
                     "flip:280:mousedown:380,296;flip:283:mouseup:380,296;")
            read = ("flip:210:mousedown:364,108;flip:213:mouseup:364,108;"
                    "flip:280:mousedown:380,272;flip:283:mouseup:380,272;")
            for label, actions, expected in (("save", write, "saved tick="), ("load", read, "restored tick=")):
                script = panel + actions + f"flip:360:shot:{label}.png;flip:395:quit"
                log = run("window-" + label, installed / "darkreign.exe", [*window, script])
                require("headless=0" in log and expected in log and "Tactics_Run returned cleanly" in log, log)
                require((profile / "save" / "darkport.sav").is_file(), "Edited filename missing")
    finally:
        uninstaller = installed / "unins000.exe"
        if uninstaller.is_file():
            run("uninstall", uninstaller, quiet)
        require(before == inventory(data), "Retail installation changed")
    require(not group.exists(), "Start menu group still installed")
    require(not (installed / "darkreign.exe").exists(), "Executable still installed")
    require(save.read_bytes() == saved, "Save changed after upgrade/uninstall")
    require(old_slot.read_bytes() == previous_bytes, "Previous version save changed after uninstall")
    require(selection.read_bytes() == remembered, "Selection changed after uninstall")
    check_account()
    print(f"PASS ZIP, upgrade, restore, uninstall and {len(before)} unchanged retail files")


if __name__ == "__main__":
    main()
