"""Installed English GOG data, SDL 3.4+. Exercise the actual camera and rendered game."""
import argparse
import os
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import tempfile

from test_display import click
from test_gameplay import loopback, require
from test_zoom_orders import Snapshot


def check_span(profile, name, span):
    report = (profile / "output.log").read_text(errors="replace")
    require(re.search(rf"captured {name}\.png .* span={span}\b", report), (profile, name, span))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("data", type=Path)
    parser.add_argument("--output", type=Path)
    parser.add_argument("--baseline", type=Path, help="Pre-zoom build for 1:1 pixel comparisons")
    parser.add_argument("--multiplayer", action="store_true")
    parser.add_argument("--port", type=int, default=29675)
    parser.add_argument("--profile", action="store_true", help="Time real SDL presentation in a hidden window")
    args = parser.parse_args()
    root = Path(tempfile.mkdtemp(prefix="dr-zoom-", dir=args.output)).resolve()
    print(root, flush=True)
    data = args.data.resolve(strict=True)
    base = [str(args.executable.resolve(strict=True)), "--headless", "--data-dir", str(data)]

    def run(name, actions, mission=False, cfg="", baseline=False, profile=False):
        folder = root / name
        folder.mkdir()
        command = [*base, "--turbo", "--user-dir", str(folder), "--max-ticks", "6100",
                   "--script-input", actions]
        if baseline:
            command[0] = str(args.baseline.resolve(strict=True))
        if mission:
            shutil.copytree(data / "dark/scenario/FIXED/SH2", folder / "dark/scenario/SINGLE/SH2")
            command.extend(["-launch=single", "-map=SH2"])
        (folder / "modernized.ini").write_text("[Display]\nBattlefield=4:3\n" + cfg + "\n", encoding="ascii")
        env = dict(os.environ, DR_CAPTURE_SIZE="1920x1080")
        if profile:
            env["DR_PROFILE_FRAMES"] = "1"
        with (folder / "output.log").open("wb") as log:
            subprocess.run(command, stdout=log, stderr=log, env=env, timeout=150, check=True)
        report = (folder / "output.log").read_text(errors="replace")
        require("returned cleanly" in report and "runtime error:" not in report and
                "fallback:" not in report, folder)
        return folder

    start = (click(980, 320, 200) + click(1130, 541, 245) + click(1180, 538, 297) +
             click(1350, 322, 423) + click(1480, 292, 202) + click(1510, 479, 84) +
             "flip:1530:move:322,143;")
    build = ("flip:1570:present:placing.png;flip:1570:shot:preview.png;" + click(1580, 322, 143) +
             "flip:1600:move:224,256;flip:1680:present:built.png;flip:1800:save:built.sav;")
    control = run("control", start + build + "flip:1820:quit")
    zoom = run("placement", start + "flip:1531:wheel:-6;" + build +
               "flip:1810:wheel:-7;flip:1860:present:far.png;flip:1870:move:639,479;"
               "flip:1940:move:245,265;flip:1950:present:corner.png;flip:1960:quit")
    check_span(zoom, "preview", 896)
    a, b = [Snapshot(folder / "built.sav") for folder in (control, zoom)]
    require(a.simulation == b.simulation and a.camera != b.camera, "Placement or order mismatch")
    require("units=2 buildings=12" in (zoom / "output.log").read_text(), "Missing building")
    print("PASS cursor-anchored construction and command parity", flush=True)

    original = ("tick:20:move:224,256;tick:100:shot:logical.png;tick:100:present:full.png;"
                "tick:850:save:dense.sav;")
    control = run("dense", original + "tick:900:quit", True)
    if args.baseline:
        reference = run("baseline", original + "tick:900:quit", True, baseline=True)
        for file in ("logical.png", "full.png", "dense.sav"):
            require((reference / file).read_bytes() == (control / file).read_bytes(), file)
        print("PASS original logical, physical and simulation parity", flush=True)
    actions = (original + "tick:120:move:550,140;tick:125:wheel:-6;tick:190:shot:sidebar.png;"
               "tick:200:move:224,256;tick:210:wheel:-3;tick:300:shot:fractional.png;"
               "tick:300:present:frac.png;tick:310:pinch:0.70710678;tick:400:shot:half.png;"
               "tick:400:present:half-view.png;tick:410:wheel:-6;tick:500:shot:wide.png;"
               "tick:500:present:wide-view.png;tick:800:present:fog.png;"
               "tick:870:zoomreset;tick:960:shot:reset.png;tick:990:quit")
    wide = run("wide", actions, True)
    for name, expected in [("sidebar", 448), ("fractional", 634), ("half", 896),
                           ("wide", 1344), ("reset", 448)]:
        check_span(wide, name, expected)
    require(Snapshot(control / "dense.sav").simulation == Snapshot(wide / "dense.sav").simulation,
            "Dense simulation diverged")
    disabled = run("no-icons", actions, True, cfg="StrategicIcons=Off")
    for capture in ("logical", "fractional", "half", "wide", "reset"):
        file = capture + ".png"
        same = (wide / file).read_bytes() == (disabled / file).read_bytes()
        require(same == (capture in ("logical", "fractional", "reset")), ("icon transition", file))
    require(Snapshot(disabled / "dense.sav").simulation == Snapshot(wide / "dense.sav").simulation,
            "Strategic icons changed simulation")
    print("PASS strategic icon transitions and simulation parity", flush=True)
    for mode, expected in [("Off", 448), ("Instant", 896)]:
        result = run(mode, "tick:30:move:224,256;tick:40:wheel:-6;tick:44:shot:mode.png;tick:80:quit",
                     True, cfg="BattleZoom=" + mode)
        check_span(result, "mode", expected)
    print("PASS wheel, pinch, reset, settings, HUD exclusion and dense simulation", flush=True)
    corner = run("corner", "tick:20:move:0,0;tick:420:move:164,289;tick:430:save:start.sav;"
                 "tick:440:pinch:0.4;tick:510:pinch:0.7;tick:590:shot:wide.png;"
                 "tick:600:move:166,288;tick:610:pinch:1.5;tick:690:pinch:2.1;"
                 "tick:770:shot:back.png;tick:780:save:back.sav;tick:790:quit", True)
    check_span(corner, "wide", 1344)
    check_span(corner, "back", 448)
    require(Snapshot(corner / "start.sav").camera == (0, 0) ==
            Snapshot(corner / "back.sav").camera, "Pinch drift at the map corner")
    print("PASS corner pinch round trip", flush=True)
    if args.multiplayer:
        loopback(base, root, args.port, "tick:20:move:224,256;tick:30:wheel:-10;tick:145:shot:wide.png;"
                 "tick:190:wheel:5;tick:230:wheel:-5;tick:300:shot:again.png;",
                 icon_modes={"host": "Always", "client": "Off"})
        for name in ("wide", "again"):
            check_span(root / "host", name, 1344)
        print("PASS maximum zoom host versus unzoomed client", flush=True)
    if args.profile:
        profile = run("profile", "tick:50:move:224,256;tick:1200:wheel:-6;tick:2500:wheel:-5;"
                      "tick:3200:move:639,479;tick:3250:move:220,260;tick:3600:move:0,0;"
                      "tick:3650:move:210,200;tick:4000:move:639,479;tick:4030:move:210,200;"
                      "tick:6000:quit", True, profile=True)
        samples = re.findall(r"\[frame\] (\w+) tick=(\d+) span=(\d+) us=(\d+)",
                             (profile / "output.log").read_text())
        for n in (448, 896, 1344):
            times = [int(us) / 1000 for _, tick, span, us in samples if int(span) == n and int(tick) > 50]
            require(len(times) > 300, "Too few frames")
            print(f"{samples[0][0]} {n} px, {len(times)} frames, mean {statistics.mean(times):.2f} ms, "
                  f"p95 {statistics.quantiles(times, n=100)[94]:.2f} ms")


if __name__ == "__main__":
    main()
