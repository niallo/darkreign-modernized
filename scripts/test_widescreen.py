"""Exercise actual indexed gameplay, SDL presentation and IGI orders with English GOG data."""
import argparse
import os
from pathlib import Path
import re
import statistics
import struct
import subprocess
import tempfile

from test_display import click as menu_click, run as run_menu
from test_gameplay import loopback
from test_zoom import check_span
from test_zoom_orders import Snapshot, click, drag, require


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("data", type=Path)
    parser.add_argument("--output", type=Path)
    parser.add_argument("--profile", action="store_true")
    parser.add_argument("--multiplayer", action="store_true")
    parser.add_argument("--port", type=int, default=29682)
    args = parser.parse_args()
    root = Path(tempfile.mkdtemp(prefix="dr-wide-", dir=args.output)).resolve()
    print(root, flush=True)

    def run(name, size, actions, config="", profile=False, fixture=False):
        folder = root / name
        folder.mkdir()
        (folder / "modernized.ini").write_text("[Display]\n" + config)
        command = [args.executable.resolve(), "--headless", "--turbo", "--data-dir", args.data.resolve(),
                   "--user-dir", folder, "-launch=single", "-map=Burn", "--max-ticks", "2400",
                   "--script-input", actions]
        if fixture:
            command.extend(["--gameplay-test", "range"])
        env = dict(os.environ, DR_CAPTURE_SIZE=size)
        if profile:
            env["DR_PROFILE_FRAMES"] = "1"
        with (folder / "output.log").open("wb") as out:
            subprocess.run(command, stdout=out, stderr=out, env=env, timeout=120, check=True)
        log = (folder / "output.log").read_text(errors="replace")
        require("returned cleanly" in log and "runtime error:" not in log and "fallback:" not in log, folder)
        if fixture:
            require("ALL_PASSED mode=range checks=2" in log, folder)
        for image in re.findall(r":present:([^;]+)", actions):
            with (folder / image).open("rb") as png:
                w, h = struct.unpack(">II", png.read(24)[16:])
            require(f"{w}x{h}" == size, (folder, w, h))
        return folder

    reference = None
    for size, width in [("640x480", 640), ("1280x720", 854), ("1280x800", 768),
                        ("1920x1080", 854), ("1920x1200", 768), ("2560x1440", 854),
                        ("3024x1964", 740), ("1366x900", 728)]:
        # Burn reaches the right map edge at 50%. Its units then shift by
        # exactly the extra logical width. Send the same orders in each view.
        dx = width - 640
        edge = width - 193
        actions = ("tick:10:move:224,256;tick:30:present:full.png;tick:35:shot:logical.png;"
                   f"tick:40:move:{edge+1},240;tick:42:wheel:-6;tick:76:shot:dock.png;"
                   "tick:80:move:224,256;tick:82:wheel:-6;tick:90:shot:easing.png;" +
                   drag(150, 250+dx, 277, 330+dx, 330) +
                   "tick:178:keydown:g;tick:196:present:half.png;tick:199:keyup:g;" +
                   click(205, 240+dx, 240) + click(235, edge, 240) +
                   "tick:265:save:orders.sav;tick:275:rclick:210,210;tick:288:move:224,256;"
                   "tick:290:wheel:-6;tick:360:shot:far.png;tick:375:present:minimum.png;"
                   "tick:384:zoomreset;tick:448:save:before.sav;" + click(460, 491+dx, 385) +
                   "tick:510:save:mini.sav;tick:530:quit")
        folder = run(size, size, actions)
        log = (folder / "output.log").read_text()
        require(f"captured logical.png ({width}x480," in log, folder)
        check_span(folder, "dock", 448)
        check_span(folder, "far", 1344)
        easing = re.search(r"captured easing.png .* span=(\d+)", log)
        require(easing and 448 < int(easing[1]) < 896, folder)
        saved = Snapshot(folder / "orders.sav")
        moves = [struct.unpack_from("<HH", c, 2) for c in saved.commands(3)]
        require(moves == [(68, 130), (84, 130)], (folder, moves))
        require(sorted(struct.unpack("<2I", saved.commands(1)[0])) == [648, 692], folder)
        if reference is None:
            reference = saved
        require(saved.simulation == reference.simulation, (folder, moves, reference.orders))
        require(Snapshot(folder / "mini.sav").camera != Snapshot(folder / "before.sav").camera, folder)
        print("PASS", size, width, moves, flush=True)

    for name, aspect in [("classic", "4:3"), ("wide10", "16:10"), ("wide9", "16:9")]:
        size = {"classic": "1280x960", "wide10": "1920x1200", "wide9": "1920x1080"}[name]
        run(name, size, "tick:10:move:216,224;tick:60:present:placement.png;tick:125:keydown:g;"
            "tick:148:present:full.png;tick:155:wheel:-6;tick:205:present:half.png;"
            "tick:215:zoomreset;tick:268:present:tower.png;tick:280:quit",
            f"Battlefield={aspect}\n", fixture=True)
    print("PASS placement, artillery, tower and range overlays", flush=True)

    # Use the real Build tab in an unfogged skirmish. The same world tile is
    # under x=374 in classic and x=481 in 16:9 before cursor-anchored zoom.
    built = []
    for name, aspect, offset, size in [("classic", "4:3", 0, "1280x960"),
                                       ("wide10", "16:10", 128, "1920x1200"),
                                       ("wide9", "16:9", 214, "1920x1080")]:
        center = offset // 2
        target = 374 + center
        actions = (menu_click(980, 320, 200) + menu_click(1130, 541, 245) +
                   menu_click(1180, 538, 297) + menu_click(1350, 322, 423) +
                   menu_click(1480, 292 + center, 202) + menu_click(1510, 479 + offset, 84) +
                   f"flip:1520:move:{target},143;flip:1526:present:full.png;flip:1531:wheel:-6;"
                   "flip:1570:present:half.png;" + menu_click(1580, target, 143) +
                   "flip:1600:move:224,256;flip:1800:save:built.sav;flip:1820:quit")
        folder = run_menu(args, root, "build-" + name, actions, size, f"Battlefield={aspect}\n")
        snapshot = Snapshot(folder / "built.sav")
        require(len(snapshot.commands(14)) == 1, folder)
        built.append(snapshot.simulation)
    require(len(set(built)) == 1, "Construction simulation differs across layouts")
    print("PASS production dock and zoomed construction parity", flush=True)

    pan = run("pan", "1920x1080",
              "tick:10:move:490,250;tick:40:wheel:-6;tick:120:save:start.sav;"
              "tick:130:mdown:535,240;tick:140:move:685,270;tick:150:mup:685,270;"
              "tick:170:save:drag.sav;tick:182:move:640,180;tick:220:save:still.sav;tick:240:quit")
    x, y = Snapshot(pan / "start.sav").camera
    require(Snapshot(pan / "drag.sav").camera == (x - 300, y - 60) ==
            Snapshot(pan / "still.sav").camera, "Drag across dock or false edge at x=640")
    print("PASS zoomed pan across dock and old right edge", flush=True)

    restored = run("reload", "1920x1080",
                   "tick:10:move:224,256;tick:40:wheel:-6;" + drag(120, 464, 277, 544, 330) +
                   click(158, 454, 240) + "tick:180:save:units.sav;tick:195:load:units.sav;"
                   "tick:246:save:restored.sav;tick:260:shot:restored.png;tick:280:quit")
    before, after = [Snapshot(restored / file) for file in ("units.sav", "restored.sav")]
    require("restored tick=180" in (restored / "output.log").read_text() and
            before.camera == after.camera and before.orders == after.orders, restored)
    check_span(restored, "restored", 448)
    print("PASS widescreen save and session reload", flush=True)

    if args.multiplayer:
        base = [str(args.executable.resolve()), "--headless", "--data-dir", str(args.data.resolve())]
        loopback(base, root, args.port, "tick:20:move:540,256;tick:30:wheel:-12;tick:140:shot:host.png;",
                 host_aspect="16:9")
        check_span(root / "host", "host", 1344)
        with (root / "host/host.png").open("rb") as image:
            require(struct.unpack(">II", image.read(24)[16:]) == (854, 480), "host layout")
        print("PASS 16:9 zoomed host against classic client", flush=True)

    if args.profile:
        for aspect in ("4:3", "16:9"):
            folder = run("profile-" + aspect.replace(":", "-"), "1920x1080",
                         "tick:10:move:224,256;tick:20:wheel:-12;tick:1750:quit",
                         f"Battlefield={aspect}\n", profile=True)
            samples = re.findall(r"\[frame\] (\w+) tick=\d+ span=1344 us=(\d+)",
                                 (folder / "output.log").read_text())
            times = [int(us) / 1000 for _, us in samples]
            require(len(times) > 300, folder)
            print(f"{aspect} {samples[0][0]} {len(times)} frames, median {statistics.median(times):.2f} ms,"
                  f" p95 {statistics.quantiles(times, n=100)[94]:.2f} ms")


if __name__ == "__main__":
    main()
