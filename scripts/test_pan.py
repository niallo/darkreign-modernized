"""Installed English GOG data, SDL 3.4+. Exercise middle-mouse drag-pan and two-finger trackpad pan."""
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
    root = Path(tempfile.mkdtemp(prefix="dr-pan-", dir=args.output)).resolve()
    print(root, flush=True)
    data = args.data.resolve(strict=True)
    base = [str(args.executable.resolve(strict=True)), "--headless", "--data-dir", str(data)]

    def run(name, actions, cfg=""):
        folder = root / name
        folder.mkdir()
        shutil.copytree(data / "dark/scenario/FIXED/SH2", folder / "dark/scenario/SINGLE/SH2")
        (folder / "modernized.ini").write_text("[Display]\nBattlefield=4:3\n" + cfg + "\n", encoding="ascii")
        command = [*base, "--turbo", "--user-dir", str(folder), "--max-ticks", "1200",
                   "-launch=single", "-map=SH2", "--script-input", actions]
        env = dict(os.environ, DR_CAPTURE_SIZE="1920x1080")
        with (folder / "output.log").open("wb") as log:
            subprocess.run(command, stdout=log, stderr=log, env=env, timeout=150, check=True)
        report = (folder / "output.log").read_text(errors="replace")
        require("returned cleanly" in report and "runtime error:" not in report and
                "fallback:" not in report, folder)
        return folder

    # Baseline untouched simulation for exact simulation parity checks.
    control = run("control", "tick:20:move:224,256;tick:40:save:start.sav;tick:420:save:end.sav;tick:440:quit")
    ctrl_start = Snapshot(control / "start.sav")
    ctrl_end = Snapshot(control / "end.sav")

    # 1. Middle-mouse drag-pan at 100% and 200% zoom, plus sidebar rejection.
    drag = run(
        "drag",
        "tick:20:move:224,256;tick:40:save:start.sav;"
        # Sidebar middle drag must be ignored.
        "tick:50:mdown:550,140;tick:55:move:500,100;tick:60:mup:500,100;tick:65:save:sidebar.sav;"
        # 100% drag: move cursor (-50, -40) -> camera moves (+50, +40) or clamped.
        "tick:80:mdown:220,240;tick:85:move:170,200;tick:90:mup:170,200;tick:95:save:drag100.sav;"
        # Zoom out to 200% (span=896) and drag (+40, +30) -> camera moves (-80, -60).
        "tick:110:move:224,256;tick:115:wheel:-6;tick:200:shot:z200.png;tick:205:save:pre200.sav;"
        "tick:210:mdown:200,220;tick:215:move:240,250;tick:220:mup:240,250;tick:225:save:drag200.sav;"
        "tick:420:save:end.sav;tick:440:quit",
    )
    check_span(drag, "z200", 896)
    s0 = Snapshot(drag / "start.sav")
    s_side = Snapshot(drag / "sidebar.sav")
    s_d100 = Snapshot(drag / "drag100.sav")
    s_pre200 = Snapshot(drag / "pre200.sav")
    s_d200 = Snapshot(drag / "drag200.sav")
    s_end = Snapshot(drag / "end.sav")
    require(s_side.camera == s0.camera, f"Sidebar drag moved camera: {s0.camera} -> {s_side.camera}")
    require(s_d100.camera == (s0.camera[0] + 50, s0.camera[1] + 40),
            f"100% drag mismatch: {s0.camera} -> {s_d100.camera}")
    require(s_d200.camera == (max(0, s_pre200.camera[0] - 80), max(0, s_pre200.camera[1] - 60)),
            f"200% drag mismatch: {s_pre200.camera} -> {s_d200.camera}")
    require(s_end.simulation == ctrl_end.simulation, "Drag-pan altered simulation state")
    print("PASS middle-mouse drag-pan at 100% and 200% zoom with sidebar exclusion and parity", flush=True)

    # 2. Two-finger trackpad pan in Auto mode coexisting with discrete wheel zoom.
    trackpad = run(
        "trackpad-auto",
        "tick:20:move:224,256;tick:40:save:start.sav;"
        "tick:50:pan:1.5,-1.5;tick:120:save:panned.sav;tick:120:shot:s100.png;"
        # Wait >400ms (in turbo mode real time is fast, so test ScrollMode=Pan/Zoom separately too).
        "tick:420:save:end.sav;tick:440:quit",
        cfg="ScrollMode=Auto",
    )
    check_span(trackpad, "s100", 448)
    tp_start = Snapshot(trackpad / "start.sav")
    tp_pan = Snapshot(trackpad / "panned.sav")
    tp_end = Snapshot(trackpad / "end.sav")
    require(tp_pan.camera[0] == tp_start.camera[0] + 27 and tp_pan.camera[1] == tp_start.camera[1] + 27,
            f"Trackpad Auto pan mismatch: {tp_start.camera} -> {tp_pan.camera}")
    require(tp_end.simulation == ctrl_end.simulation, "Trackpad pan altered simulation state")
    print("PASS two-finger trackpad pan in Auto mode", flush=True)

    # 3. ScrollMode=Pan pans on discrete wheel while pinch still zooms.
    pan_mode = run(
        "scroll-pan",
        "tick:20:move:224,256;tick:40:save:start.sav;"
        "tick:50:wheel:-2;tick:120:save:panned.sav;tick:120:shot:nozoom.png;"
        "tick:140:pinch:0.5;tick:220:shot:pinched.png;"
        "tick:420:save:end.sav;tick:440:quit",
        cfg="ScrollMode=Pan",
    )
    check_span(pan_mode, "nozoom", 448)
    check_span(pan_mode, "pinched", 896)
    pm_start = Snapshot(pan_mode / "start.sav")
    pm_pan = Snapshot(pan_mode / "panned.sav")
    pm_end = Snapshot(pan_mode / "end.sav")
    require(pm_pan.camera == (pm_start.camera[0], pm_start.camera[1] + 36),
            f"ScrollMode=Pan wheel mismatch: {pm_start.camera} -> {pm_pan.camera}")
    require(pm_end.simulation == ctrl_end.simulation, "ScrollMode=Pan altered simulation state")
    print("PASS ScrollMode=Pan with pinch zoom and parity", flush=True)

    # 4. ScrollMode=Zoom routes fractional/2D wheel to zoom instead of pan.
    zoom_mode = run(
        "scroll-zoom",
        "tick:20:move:224,256;tick:40:save:start.sav;"
        "tick:50:pan:0.5,-6.0;tick:140:shot:zoomed.png;"
        "tick:420:save:end.sav;tick:440:quit",
        cfg="ScrollMode=Zoom",
    )
    check_span(zoom_mode, "zoomed", 896)
    zm_end = Snapshot(zoom_mode / "end.sav")
    require(zm_end.simulation == ctrl_end.simulation, "ScrollMode=Zoom altered simulation state")
    print("PASS ScrollMode=Zoom and simulation parity", flush=True)


if __name__ == "__main__":
    main()
