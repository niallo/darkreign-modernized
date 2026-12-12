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

    def run(label, exe, flags):
        log = work / (label + ".log")
        with log.open("wb") as stream:
            subprocess.run([exe, *flags], cwd=work, env=env, stdout=stream,
                           stderr=stream, check=True, timeout=90)
        return log.read_text(encoding="utf-8", errors="replace")

    retail_hashes = {record[2] for record in before.values()}
    with zipfile.ZipFile(build / "dist" / (stem + ".zip")) as archive:
        for name in archive.namelist():
            require(hashlib.sha256(archive.read(name)).digest() not in retail_hashes,
                    f"Retail file in package: {name}")
        archive.extractall(portable)

    quiet = ["/VERYSILENT", "/SUPPRESSMSGBOXES", "/NORESTART"]
    install = [*quiet, "/NOICONS", "/DIR=" + str(installed)]
    play = ["--headless", "--user-dir", profile, "--turbo", "--max-ticks", "300",
            "-launch=single", "-map=Burn"]
    save = profile / "test.sav"
    try:
        log = run("portable", portable / "darkreign.exe",
                  [*play, "--data-dir", data, "--original", "--script-input", "tick:100:save:test.sav"])
        require("edition=original" in log and "saved tick=100" in log, log)
        saved = save.read_bytes()
        (profile / "data_dir.txt").write_text(str(data) + "\n", encoding="utf-8")
        run("install", previous, install)
        require(save.read_bytes() == saved, "Save changed on install")
        run("upgrade", setup, install)
        for file in portable.rglob("*"):
            if file.is_file():
                require(file.read_bytes() == (installed / file.relative_to(portable)).read_bytes(),
                        f"Installer payload differs: {file}")
        log = run("expansion", installed / "darkreign.exe", play)
        require("edition=expansion" in log and "g_gameTick=300" in log, log)
        log = run("restore", installed / "darkreign.exe",
                  [*play, "--original", "--script-input", "tick:150:load:test.sav"])
        require("restored tick=100" in log and "g_gameTick=300" in log, log)
    finally:
        uninstaller = installed / "unins000.exe"
        if uninstaller.is_file():
            run("uninstall", uninstaller, quiet)
        require(before == inventory(data), "Retail installation changed")
    require(not (installed / "darkreign.exe").exists(), "Executable still installed")
    require(save.read_bytes() == saved, "Save changed after upgrade/uninstall")
    check_account()
    print(f"PASS ZIP, upgrade, restore, uninstall and {len(before)} unchanged retail files")


if __name__ == "__main__":
    main()
