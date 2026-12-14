"""Installed English GOG data, SDL 3.4+. Exercise WASD camera, Option+1..4/F5..F8 bookmarks, and Cmd+=/−/0 zoom."""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

from test_gameplay import require
from test_zoom_orders import Snapshot


def check_span(profile, name, span):
    report = (profile / "output.log").read_text(errors="replace")
    require(re.search(rf"captured {name}\.png .* span={span}\b", report), (profile, name, span))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("data", type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    root = Path(tempfile.mkdtemp(prefix="dr-hotkeys-", dir=args.output)).resolve()
    print(root, flush=True)
    data = args.data.resolve(strict=True)
    base = [str(args.executable.resolve(strict=True)), "--headless", "--data-dir", str(data)]

    def run(name, actions, ini=""):
        folder = root / name
        folder.mkdir()
        shutil.copytree(data / "dark/scenario/FIXED/SH2", folder / "dark/scenario/SINGLE/SH2")
        (folder / "modernized.ini").write_text(ini + "\n[Display]\nBattlefield=4:3\n", encoding="ascii")
        command = [*base, "--turbo", "--user-dir", str(folder), "--max-ticks", "1200",
                   "-launch=single", "-map=SH2", "--script-input", actions]
        env = dict(os.environ, DR_CAPTURE_SIZE="1920x1080")
        with (folder / "output.log").open("wb") as log:
            subprocess.run(command, stdout=log, stderr=log, env=env, timeout=150, check=True)
        report = (folder / "output.log").read_text(errors="replace")
        require("returned cleanly" in report and "runtime error:" not in report and
                "fallback:" not in report, folder)
        return folder

    # Control run for exact simulation parity.
    control = run("control", "tick:20:move:224,256;tick:40:save:start.sav;tick:460:save:end.sav;tick:480:quit")
    ctrl_start = Snapshot(control / "start.sav")
    ctrl_end = Snapshot(control / "end.sav")

    # 1. Classic mode: holding D/S does not pan the camera.
    classic = run(
        "classic",
        "tick:20:move:224,256;tick:40:save:start.sav;"
        "tick:50:keydown:d;tick:50:keydown:s;tick:75:keyup:d;tick:75:keyup:s;"
        "tick:90:save:after.sav;tick:460:save:end.sav;tick:480:quit",
        ini="[Game]\nCameraKeys=Classic",
    )
    require(Snapshot(classic / "after.sav").camera == ctrl_start.camera, "Classic mode moved on WASD")
    print("PASS Classic mode ignores WASD camera pan", flush=True)

    # 2. WASD mode + Option+Shift+1 / Option+1 bookmarks + Shift+F5 / F5 + Cmd+-/Cmd+0 zoom.
    cmd_zoom_out = "".join(f"tick:{130 + i * 2}:hotkey:cmd+-;" for i in range(6))
    wasd = run(
        "wasd",
        "tick:20:move:224,256;tick:40:save:start.sav;"
        # Save bookmark 1 at start position using Option+Shift+1.
        "tick:45:hotkey:alt+shift+1;"
        # Pan away using D and S.
        "tick:55:keydown:d;tick:55:keydown:s;tick:85:keyup:d;tick:85:keyup:s;"
        "tick:95:save:panned.sav;"
        # Save bookmark 2 at panned position using Shift+F6.
        "tick:100:hotkey:shift+f6;"
        # Zoom out to 200% (span=896) using Cmd+-.
        + cmd_zoom_out +
        "tick:220:shot:z200.png;"
        # Jump back to bookmark 1 at 200% zoom using Option+1.
        "tick:230:hotkey:alt+1;tick:240:save:bm1_200.sav;"
        # Reset zoom to 100% using Cmd+0 and jump to bookmark 1 & bookmark 2.
        "tick:250:hotkey:cmd+0;tick:340:shot:z100.png;"
        "tick:350:hotkey:alt+1;tick:360:save:bm1_100.sav;"
        "tick:370:hotkey:f6;tick:380:save:bm2_100.sav;"
        "tick:460:save:end.sav;tick:480:quit",
        ini="[Game]\nCameraKeys=WASD",
    )
    check_span(wasd, "z200", 896)
    check_span(wasd, "z100", 448)
    s0 = Snapshot(wasd / "start.sav")
    s_pan = Snapshot(wasd / "panned.sav")
    s_bm1_200 = Snapshot(wasd / "bm1_200.sav")
    s_bm1_100 = Snapshot(wasd / "bm1_100.sav")
    s_bm2_100 = Snapshot(wasd / "bm2_100.sav")
    s_end = Snapshot(wasd / "end.sav")

    require(s_pan.camera[0] > s0.camera[0] and s_pan.camera[1] > s0.camera[1],
            f"WASD did not pan: {s0.camera} -> {s_pan.camera}")
    # Saved games record the camera center in original 1:1 coordinates, so jumping
    # to bookmark 1 at 200% zoom reproduces the exact same saved origin.
    require(s_bm1_200.camera == s0.camera,
            f"Bookmark 1 at 200% mismatch: {s0.camera} -> {s_bm1_200.camera}")
    require(s_bm1_100.camera == s0.camera, f"Bookmark 1 at 100% mismatch: {s0.camera} -> {s_bm1_100.camera}")
    require(s_bm2_100.camera == s_pan.camera, f"F5 bookmark mismatch: {s_pan.camera} -> {s_bm2_100.camera}")
    require(s_end.simulation == ctrl_end.simulation, "WASD/bookmarks/Cmd-zoom altered simulation state")
    print("PASS WASD pan, Option+1/F5 bookmarks across zoom, Cmd+-/Cmd+0 zoom, and simulation parity", flush=True)


if __name__ == "__main__":
    main()
