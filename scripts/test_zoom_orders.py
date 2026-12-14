"""Exercise tactical zoom through actual IGI orders using English GOG data and SDL 3.4+."""

import argparse
import os
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile


def require(condition, message):
    if not condition:
        raise RuntimeError(message)


def click(tick, x, y):
    return f"tick:{tick}:mousedown:{x},{y};tick:{tick + 6}:mouseup:{x},{y};"


def drag(tick, x, y, end_x, end_y):
    return (f"tick:{tick}:mousedown:{x},{y};tick:{tick + 10}:move:{end_x},{end_y};"
            f"tick:{tick + 20}:mouseup:{end_x},{end_y};")


class Snapshot:
    """Read the portable records in native_save_format.h and save_orders.cpp."""
    def __init__(self, path):
        data = path.read_bytes()
        magic, size, _, repeated_size = struct.unpack_from("<4I", data, 988)
        body = data[1004:]
        require(magic == 0x44523634 and size == repeated_size == len(body), path)
        _, version, _, _, x, y, _, _, units, buildings = struct.unpack_from("<10i", body)
        require(version in (3, 4), path)
        self.camera = (x, y)
        # Exclude just the two presentation-only camera coordinates. Include
        # the tick, all teams, all entity records and the full order journal.
        self.simulation = body[:16] + body[24:]
        self.units = {}
        pos = 1156
        for _ in range(units):
            state = struct.unpack_from("<16i", body, pos)
            self.units[state[0]] = state
            pos += 64
        pos += buildings * 20
        self.orders = []
        while pos < len(body):
            _, length, kind, team = struct.unpack_from("<IHBB", body, pos)
            pos += 8
            if team == 0:
                self.orders.append((kind, body[pos:pos + length]))
            pos += length
        require(pos == len(body), path)

    def commands(self, kind):
        return [payload for code, payload in self.orders if code == kind]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("data", type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    root = Path(tempfile.mkdtemp(prefix="dr-zoom-orders-", dir=args.output)).resolve()
    print(root, flush=True)

    def run(name, script, mission="Burn", aspect="4:3"):
        profile = root / name
        profile.mkdir()
        (profile / "modernized.ini").write_text(f"[Display]\nBattlefield={aspect}\n")
        if mission == "SH1":
            # Direct launch uses SINGLE. Keep the fixed mission intact and
            # copy it under that alias inside this test's disposable profile.
            shutil.copytree(args.data / "dark/scenario/FIXED/SH1",
                            profile / "dark/scenario/SINGLE/SH1")
        with (profile / "game.log").open("wb") as log:
            subprocess.run([args.executable.resolve(), "--headless", "--turbo",
                            "--data-dir", args.data.resolve(), "--user-dir", profile,
                            "-launch=single", "-map=" + mission, "--max-ticks", "950",
                            "--script-input", script], stdout=log, stderr=log,
                           timeout=60, check=True, env=dict(os.environ, DR_CAPTURE_SIZE="1920x1080"))
        log = (profile / "game.log").read_text(errors="replace")
        require("returned cleanly" in log and "runtime error:" not in log, profile)
        return profile

    group = ("tick:10:move:224,256;tick:40:wheel:-6;" + drag(120, 250, 277, 330, 330) +
             "tick:180:shot:selected.png;")
    move = run("move", group + click(185, 215, 240) +
               "tick:216:save:move.sav;tick:240:move:0,174;tick:244:pinch:0.667;"
               "tick:274:move:224,256;tick:330:save:edge.sav;tick:344:wheel:4;"
               "tick:404:wheel:-4;tick:490:save:center.sav;tick:498:key:h;"
               "tick:544:shot:home.png;tick:544:save:home.sav;" + click(565, 344, 371) +
               "tick:702:save:finished.sav;tick:720:rclick:200,200;tick:750:move:491,385;" +
               click(765, 491, 385) + "tick:792:save:mini.sav;tick:800:shot:mini.png;"
               "tick:820:load:finished.sav;tick:865:save:resumed.sav;tick:890:quit")
    initial = Snapshot(move / "move.sav")
    edge = Snapshot(move / "edge.sav")
    home = Snapshot(move / "home.sav")
    final = Snapshot(move / "finished.sav")
    resumed = Snapshot(move / "resumed.sav")
    require("restored tick=702" in (move / "game.log").read_text(errors="replace") and
            resumed.camera == final.camera and resumed.orders == final.orders,
            "Zoomed save did not restore the camera or order history")
    require(sorted(struct.unpack("<2I", initial.commands(1)[0])) == [648, 692], "Drag selection")
    require(initial.camera[0] > edge.camera[0] and edge.camera == Snapshot(move / "center.sav").camera,
            "Edge scroll during pinch or zoom round trip")
    require(home.camera[0] > edge.camera[0] and Snapshot(move / "mini.sav").camera[1] < home.camera[1],
            "Home or minimap jump")
    require([struct.unpack_from("<HH", c, 2) for c in final.commands(3)] == [(66, 130), (72, 136)],
            "Wrong move tile after zoom")
    for unit in (648, 692):
        require(initial.units[unit][14:16] == (66, 130) and
                abs(final.units[unit][12] - 72) + abs(final.units[unit][13] - 136) <= 1,
                f"Unit {unit} did not follow both orders")

    paths = run("paths", group + "tick:184:key:p;" + click(206, 547, 108) +
                "tick:235:move:197,303;" + click(246, 197, 303) + click(284, 223, 223) +
                "tick:310:shot:paths.png;tick:316:move:209,343;tick:318:pinch:0.667;"
                "tick:430:move:280,360;" + drag(440, 280, 360, 301, 371) +
                "tick:500:shot:dragged.png;" + click(520, 547, 160) +
                "tick:575:save:paths.sav;tick:600:quit")
    result = Snapshot(paths / "paths.sav")
    require([struct.unpack_from("<HH", c, 2) for c in result.commands(8)] == [(67, 136), (66, 129)],
            "Wrong waypoint after pinch and drag")
    require(all(result.units[i][3] == 9 for i in (648, 692)), "Trail execution")

    def combat(name, zoom, box, x, y):
        return run(name, "tick:10:move:224,256;" + ("tick:40:wheel:-6;" if zoom else "") +
                   drag(120, *box) + f"tick:184:key:a;tick:195:move:{x},{y};tick:210:shot:target.png;" +
                   click(215, x, y) + "tick:245:save:target.sav;" +
                   ("tick:265:pinch:0.667;" if zoom else "") +
                   "tick:350:shot:engage.png;tick:350:present:combat.png;"
                   "tick:380:save:engage.sav;tick:420:quit", "SH1")

    classic = combat("classic", False, (10, 193, 439, 390), 241, 168)
    zoomed = combat("zoomed", True, (118, 336, 337, 429), 233, 318)
    # Shift the view by 240 pixels after selecting. The same attack now
    # targets x=588, in what used to be the command panel.
    wide = run("wide-combat", "tick:10:move:331,256;" + drag(120, 117, 193, 546, 390) +
               "tick:148:mdown:300,250;tick:156:move:540,250;tick:166:mup:540,250;"
               "tick:184:key:a;tick:195:move:588,168;tick:210:shot:target.png;" +
               click(215, 588, 168) + "tick:245:save:target.sav;tick:350:present:combat.png;"
               "tick:380:save:engage.sav;tick:420:quit", "SH1", "16:9")
    for save in ("target.sav", "engage.sav"):
        a, b = Snapshot(classic / save), Snapshot(zoomed / save)
        require(a.simulation == Snapshot(wide / save).simulation, f"Widescreen attack mismatch in {save}")
        require(a.camera != b.camera, "Expected different viewports")
        require(a.simulation == b.simulation, f"Simulation or command mismatch in {save}")
        require(len(b.commands(1)[0]) == 24 * 4 and
                struct.unpack_from("<HH", b.commands(5)[0]) == (55, 107), "Combat selection or target")
    print("PASS zoomed selection, move, edge scroll, minimap, waypoints, targeting and combat parity")


if __name__ == "__main__":
    main()
