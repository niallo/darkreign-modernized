"""Exercise the battle HUD with private English expansion profiles."""
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

from test_zoom_orders import Snapshot, click, drag, require

exe, data = [Path(a).resolve(strict=True) for a in sys.argv[1:3]]
root = Path(tempfile.mkdtemp(prefix="dr-hud-", dir="build")).resolve()
print(root, flush=True)


def run(name, actions, mission="SH2"):
    folder = root / name
    folder.mkdir()
    if mission == "SH2":
        shutil.copytree(data / "dark/scenario/FIXED/SH2", folder / "dark/scenario/SINGLE/SH2")
    (folder / "modernized.ini").write_text("[Display]\nBattlefield=4:3\n")
    with (folder / "log").open("wb") as log:
        subprocess.run([exe, "--headless", "--turbo", "--data-dir", data, "--user-dir", folder,
                        "-launch=single", "-map=" + mission, "--max-ticks", "1300",
                        "--script-input", actions], stdout=log, stderr=subprocess.STDOUT,
                       env=dict(os.environ, DR_CAPTURE_SIZE="1280x960"), timeout=90, check=True)
    report = (folder / "log").read_text(errors="replace")
    require("returned cleanly" in report and "runtime error:" not in report, folder)
    return folder


start = "tick:10:move:224,256;"
end = "tick:230:save:end.sav;tick:240:quit"
control = run("control", start + end)
group = run("group", start + "tick:40:key:f9;tick:50:keydown:ctrl;tick:55:key:1;tick:60:keyup:ctrl;"
            "tick:80:shot:army.png;tick:90:save:start.sav;" + click(100, 396, 430) +
            "tick:117:shot:solo.png;tick:125:key:1;tick:135:key:1;tick:155:shot:group.png;" + end)
require(Snapshot(group/"end.sav").camera != Snapshot(group/"start.sav").camera, group)
require(Snapshot(group/"end.sav").simulation == Snapshot(control/"end.sav").simulation, group)
print("PASS army selection, group centering and simulation parity", flush=True)

pair = start + "tick:40:wheel:-6;" + drag(120, 250, 277, 330, 330)
move = pair + click(185, 215, 240) + "tick:208:move:154,298;"
preview = run("preview", move + "tick:210:keydown:shift;tick:217:shot:route.png;tick:220:keyup:shift;" + end, "Burn")
plain = run("plain", move + "tick:217:shot:route.png;" + end, "Burn")
require((preview/"route.png").read_bytes() != (plain/"route.png").read_bytes(), preview)
require(Snapshot(preview/"end.sav").simulation == Snapshot(plain/"end.sav").simulation, preview)
print("PASS Shift destinations change presentation only", flush=True)
trail = run("trail", pair + "tick:184:key:p;" + click(206, 547, 108) + "tick:235:move:197,303;" + click(246, 197, 303) +
            click(284, 223, 223) + click(332, 547, 160) +
            "tick:365:key:o;tick:380:keydown:shift;tick:410:shot:trail.png;tick:415:save:path.sav;tick:430:quit", "Burn")
require(len(Snapshot(trail/"path.sav").commands(8)) == 2, trail)
print("PASS two-waypoint execution and preview", flush=True)

economy = run("economy", start + "tick:40:key:f10;tick:60:shot:income.png;tick:72:key:comma;"
              "tick:90:save:first.sav;" + click(110, 356, 93) +
              "tick:135:save:next.sav;tick:155:key:f10;" + end)
require(Snapshot(economy/"first.sav").camera != Snapshot(economy/"next.sav").camera, economy)
require(Snapshot(economy/"end.sav").simulation == Snapshot(control/"end.sav").simulation, economy)
print("PASS idle rig cycling by keyboard and panel, simulation parity", flush=True)

behavior = run("behavior", pair + "tick:180:key:o;" +
               "".join(click(210+i*45, 342, 253+i*19) for i in range(6)) +
               "tick:462:shot:custom.png;tick:470:save:end.sav;tick:485:quit", "Burn")
journal = Snapshot(behavior/"end.sav")
for command, values in [(26, [0,1,2,0,2]), (27, [0,1,0,2,1]), (28, [0,1,2,1,2])]:
    require(journal.commands(command) == [bytes([v]) for v in values], behavior)
print("PASS five behavior presets and Custom without extra orders", flush=True)
