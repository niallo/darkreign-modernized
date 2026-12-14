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
