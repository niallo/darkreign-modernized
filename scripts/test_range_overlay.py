"""Installed English GOG data. Exercise IGI, indexed rendering and order parity."""
import argparse
import hashlib
import os
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import tempfile

from test_gameplay import loopback
from test_zoom_orders import Snapshot, drag, require


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("data", type=Path)
    parser.add_argument("--output", type=Path)
    parser.add_argument("--baseline", type=Path, help="Output folder from the pre-legend overlay test")
    parser.add_argument("--multiplayer", action="store_true")
    parser.add_argument("--port", type=int, default=29679)
    args = parser.parse_args()
    root = Path(tempfile.mkdtemp(prefix="dr-range-", dir=args.output)).resolve()
    print(root, flush=True)
    base = [str(args.executable.resolve()), "--headless", "--data-dir", str(args.data.resolve())]

    def run(name, mode, actions, mission="Burn", fixture=False, settings=""):
        folder = root / name
        folder.mkdir()
        if mission == "SH1":
            shutil.copytree(args.data / "dark/scenario/FIXED/SH1", folder / "dark/scenario/SINGLE/SH1")
        (folder / "modernized.ini").write_text(f"[Display]\nBattlefield=4:3\nRangeOverlay={mode}\n{settings}")
        command = [*base, "--turbo", "--user-dir", str(folder), "-launch=single", "-map=" + mission,
                   "--max-ticks", "600", "--script-input", actions]
        if fixture:
            command += ["--gameplay-test", "range-aa" if fixture == "aa" else "range"]
        with (folder / "output.log").open("wb") as out:
            subprocess.run(command, stdout=out, stderr=out, check=True, timeout=60,
                           env=dict(os.environ, DR_PROFILE_RANGE="1", DR_CAPTURE_SIZE="1920x1080"))
        log = (folder / "output.log").read_text(errors="replace")
        require("returned cleanly" in log and "runtime error:" not in log, folder)
        if mode == "Off":
            require("[range]" not in log, folder)
        return folder, log

    # Use identical source, cursor, command and capture timing with each setting.
    placement = ("tick:10:move:120,368;tick:44:shot:flat.png;tick:46:move:96,440;tick:54:shot:ghost-overlap.png;tick:60:move:120,224;tick:78:shot:low.png;"
                 "tick:82:move:216,224;tick:96:shot:high.png;tick:105:wheel:-6;tick:112:shot:placing.png;"
                 "tick:119:zoomreset;tick:125:keydown:g;tick:148:shot:artillery.png;tick:155:wheel:-6;"
                 "tick:194:shot:far.png;tick:201:keyup:g;tick:210:shot:released.png;tick:215:zoomreset;"
                 "tick:225:keydown:g;tick:268:shot:built.png;tick:280:quit")
    off, _ = run("control", "Off", placement, fixture=True)
    smart, log = run("placement", "Smart", placement, fixture=True)
    require("placement=1" in log and "weapons=1 sight=9" in log and
            "sources=2 changed=2 placement=0" in log and "ALL_PASSED mode=range checks=2" in log, smart)
    origins = re.findall(r"sources=2 changed=2 placement=(\d) origin=(\d+,\d+)", log)
    require(len(origins) >= 4 and origins[-1] == ("0",origins[-2][1]), origins)
    for name in ("flat", "low", "high", "placing", "artillery", "far", "released", "built"):
        file = name + ".png"
        require(((off / file).read_bytes() == (smart / file).read_bytes()) == (name == "released"), file)
    print("PASS guard tower, elevation, artillery, key release")
    aa, aa_log = run("anti-air", "Smart", placement, fixture="aa")
    require("ALL_PASSED mode=range-aa" in aa_log and
            re.search(r"sources=2 .*placement=0 .*keys=60\b", aa_log), aa)
    require("keys=61" in log and "keys=23" in log, "tower or artillery legend")
    require((aa / "built.png").is_file(), aa)
    vision = ("tick:10:move:224,256;tick:40:wheel:-6;" + drag(120, 250, 277, 330, 330) +
              "tick:152:shot:hint.png;tick:162:keydown:g;tick:180:shot:vision.png;tick:184:present:classic.png;tick:186:move:48,454;tick:196:shot:overlap.png;tick:200:quit")
    _, log = run("scouts", "Smart", vision, settings="ScalingMode=classic\nCRTMode=classic\n")
    require("sources=2" in log and "weapons=0 sight=12" in log, "scouts")
    soldier, soldier_log = run("soldier", "Always",
        "tick:10:move:224,256;" + drag(120, 15, 206, 42, 254) + "tick:185:shot:soldier.png;tick:200:quit", "SH1")
    require("sources=1 " in soldier_log and "keys=61" in soldier_log, soldier)
    require("keys=4" in log and (root / "scouts/hint.png").is_file(), "missing scout capture")
    # Exercise teardown and a fresh IGI session while Always Selected is active.
    restored, replay = run("restored", "Always", "tick:10:move:224,256;tick:40:wheel:-6;" +
        drag(120, 250, 277, 330, 330) + "tick:180:save:units.sav;tick:195:load:units.sav;"
        "tick:230:key:e;tick:260:shot:restored.png;tick:280:quit")
    require("restored tick=180" in replay and "[range]" in replay.split("restored tick=180")[-1], restored)
    ticks = [150, 180, 204, 250, 312, 356, 422, 480]
    actions = ("tick:10:move:224,256;" + drag(120, 10, 193, 439, 390) +
               "tick:160:keydown:g;tick:180:shot:group.png;tick:190:move:224,256;tick:195:wheel:-6;"
               "tick:204:shot:transition.png;tick:235:shot:half.png;tick:246:keyup:g;"
               "tick:260:shot:released.png;tick:265:wheel:-6;tick:290:keydown:g;tick:312:shot:wide.png;"
               "tick:320:move:0,220;tick:334:move:225,256;tick:350:keyup:g;tick:360:keydown:g;"
               "tick:413:shot:pan.png;tick:418:present:pan-view.png;tick:465:keyup:g;tick:490:quit;")
    # Input actions are sorted by the script runner.
    actions += "".join(f"tick:{t}:save:{t}.sav;" for t in ticks)
    hashes = {}
    for mode in ("Off", "Smart", "Always"):
        folder, log = run(mode, mode, actions, "SH1")
        hashes[mode] = [hashlib.sha256(Snapshot(folder / f"{t}.sav").simulation).hexdigest() for t in ticks]
        for file, span in (("group", 448), ("half", 896), ("wide", 1344)):
            require(re.search(rf"captured {file}\.png .* span={span}\b", log), (folder, file))
        if mode == "Off":
            continue
        require(re.search(r"captured transition.png .* span=[5-8]\d\d",log), "no smooth transition")
        for n in (448,896,1344):
            steady = [float(v) for v in re.findall(rf"changed=0 .* span={n} eval=[\d.]+ us=([\d.]+)",log)]
            require(steady, (folder,n))
            print(mode, "span", n, "cached median us", statistics.median(steady))
        legend = [float(t) for t in re.findall(r"legend=([\d.]+) keys=63\b", log)]
        require(legend, "mixed selection legend")
        print(mode, "legend median us", statistics.median(legend), "max", max(legend))
        samples = re.findall(r"sources=(\d+) changed=(\d+).* us=([\d.]+)", log)
        require(any(int(n) >= 20 for n, _, _ in samples), folder)
        for update in (True, False):
            times = [float(t) for _, changed, t in samples if bool(int(changed)) == update]
            print(mode, "changed" if update else "cached", len(times), "median us",
                  statistics.median(times), "max", max(times))
    require(hashes["Off"] == hashes["Smart"] == hashes["Always"], hashes)
    if args.baseline:
        for mode, current in hashes.items():
            baseline = [hashlib.sha256(Snapshot(args.baseline / mode / f"{t}.sav").simulation).hexdigest()
                        for t in ticks]
            require(baseline == current, f"{mode} simulation changed from pre-legend capture")
        print("PASS pre-legend simulation parity")
    for name in ("group", "transition", "half", "wide", "pan", "released"):
        a, b, c = [(root / mode / (name + ".png")).read_bytes() for mode in ("Off", "Smart", "Always")]
        require(a != c and b == (a if name == "released" else c), name)
    print("PASS 24-unit selection, camera, settings, simulation SHA-256 at", ticks)
    if args.multiplayer:
        os.environ["DR_PROFILE_RANGE"] = "1"
        loopback(base, root, args.port, "tick:20:move:224,256;tick:30:wheel:-10;tick:65:key:e;"
                 "tick:82:keydown:g;tick:145:shot:host.png;tick:150:keyup:g;tick:190:wheel:5;"
                 "tick:212:keydown:g;tick:230:wheel:-5;tick:300:keyup:g;")
        require("legend=" in (root / "host/output.log").read_text(errors="replace"), "no host legend")
        require("legend=" not in (root / "client/output.log").read_text(errors="replace"), "client overlay")


if __name__ == "__main__":
    main()
