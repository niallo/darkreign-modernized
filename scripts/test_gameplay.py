"""Run opted-in installed-data tests against a native build or unpacked ZIP."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile
import time

from test_zoom_orders import Snapshot


def require(condition, detail):
    if not condition:
        raise RuntimeError(detail)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("data", type=Path)
    parser.add_argument("--output", type=Path)
    parser.add_argument("--compare-saves", type=Path, metavar="OTHER_RUN",
                        help="Compare and load both saves from another native test run")
    parser.add_argument("--multiplayer", action="store_true")
    parser.add_argument("--port", type=int, default=29674)
    args = parser.parse_args()
    output = Path(tempfile.mkdtemp(prefix="dr-test-", dir=args.output)).resolve()
    print(f"Test output in {output}", flush=True)
    base = [str(args.executable.resolve(strict=True)), "--headless",
            "--data-dir", str(args.data.resolve(strict=True))]
    failures = []

    def run(name, flags, checks, imported=None, env=None):
        profile = output / name
        profile.mkdir(exist_ok=True)
        if imported:
            shutil.copyfile(imported, profile / "imported.sav")
        command = [*base, "--turbo", "--user-dir", str(profile), *flags]
        log = profile / ("relaunch.log" if (profile / "output.log").exists() else "output.log")
        with log.open("wb") as stream:
            try:
                status = subprocess.run(command, env=env, stdout=stream, stderr=stream, timeout=150).returncode
            except subprocess.TimeoutExpired:
                status = "timed out"
        text = log.read_text(errors="replace")
        missing = [pattern for pattern in checks if not re.search(pattern, text)]
        if status or missing or "Tactics_Run returned cleanly" not in text:
            print(f"FAIL {name} exit={status} missing={missing} see {log}", flush=True)
            failures.append(name)
        else:
            print(f"PASS {name} {log.stem}", flush=True)
        return text

    burn = ["-launch=single", "-map=Burn"]
    restored = r"restored tick=100 .*units=([1-9]\d*)/\1 buildings=([1-9]\d*)/\2"
    for edition in ("original", "expansion"):
        flags = ["--original"] if edition == "original" else []
        name = f"save-{edition}"
        log = run(name, [*flags, *burn, "--max-ticks", "600", "--script-input",
                         "tick:100:save:quick.sav;tick:200:load:quick.sav"],
                  [f"edition={edition}", "saved tick=100", restored, "g_gameTick=600"])
        crcs = re.findall(r"crc=(0x\w+)", log)
        if len(crcs) != 2 or crcs[0] != crcs[1] or not (output / name / "quick.sav").is_file():
            failures.append(f"{name} checksum or file")
            continue
        if args.compare_saves:
            other = args.compare_saves / name / "quick.sav"
            if other.read_bytes() != (output / name / "quick.sav").read_bytes():
                failures.append(f"{name} differs from {other}")
            run(f"import-{edition}", [*flags, *burn, "--max-ticks", "600", "--script-input",
                                      "tick:200:load:imported.sav"],
                [f"edition={edition}", restored + f" crc={crcs[0]}", "g_gameTick=600"], other)

    snapshot = (output / "save-expansion" / "quick.sav").read_bytes()
    damaged = bytearray(snapshot)
    damaged[-7] ^= 1
    # Sized header, checksum, body prefix, sized payload.
    end = 4 + int.from_bytes(snapshot[:4], "little")
    body = end + 4 + 12
    invalid = {
        "checksum": damaged,
        "prefix": snapshot[:2],
        "header": snapshot[:end+2],
        "length": bytes(4) + snapshot[4:],
        "body": snapshot[:body] + bytes(4) + snapshot[body+4:],
        "short": snapshot[:-1],
    }
    folder = output / "bad-checksum"
    folder.mkdir()
    for name, data in invalid.items():
        (folder / f"{name}.sav").write_bytes(data)
    commands = ";".join(f"tick:{120+i*20}:load:{name}.sav" for i, name in enumerate(invalid))
    log = run("bad-checksum", [*burn, "--max-ticks", "320", "--script-input", commands],
              ["CRC mismatch", "g_gameTick=320", *(rf"load\({name}\.sav, 0\) -> 1" for name in invalid)])
    if "restored tick=" in log:
        failures.append("restored damaged save")

    # Same formation and target in both modes. The group should respond
    # sooner without changing the default AI scheduler.
    times = {}
    for name, mode, flags in (("classic", "paths", ["--classic-pathfinding"]),
                              ("enhanced", "paths", []), ("redirect", "redirect", []),
                              ("auto-classic", "automatic", ["--classic-pathfinding"]),
                              ("auto", "automatic", [])):
        log = run("paths-" + name, [*burn, *flags, "--max-ticks", "200", "--gameplay-test", mode],
                  [f"ALL_PASSED mode={mode}"])
        match = re.search(r"group ready in (\d+) ticks", log)
        if match:
            times[name] = int(match[1])
    if (len(times) != 5 or times["auto-classic"] != times["auto"] or
            max(times["enhanced"], times["redirect"]) >= times["classic"] / 2):
        failures.append(f"group response times {times}")

    for mode in ("buildings", "abilities", "morph"):
        run(mode, [*burn, "--max-ticks", "15000", "--gameplay-test", mode],
            [f"ALL_PASSED mode={mode}"])

    # Burn is a scripted mission where the enemy mines minerals. Use the
    # default Instant Action match to observe water collection by a new AI.
    run("ai_harvesters", ["--max-ticks", "9000", "--gameplay-test", "ai_harvesters",
                          "--script-input", "flip:980:mousedown:320,200;flip:983:mouseup:320,200;"
                          "flip:1350:mousedown:322,423;flip:1353:mouseup:322,423;flip:8500:quit"],
        ["Configured Instant Action: map=2ALASKA", "ALL_PASSED mode=ai_harvesters"])

    # Use real menu controls and restart with the same profile. Direct save
    # commands bypass edit boxes, directory enumeration and list selection.
    def clicks(events):
        actions = []
        for flip, x, y in events:
            actions.extend([f"flip:{flip}:mousedown:{x},{y}", f"flip:{flip+3}:mouseup:{x},{y}"])
        return ";".join(actions) + ";"

    def menu(start, flip, save):
        panel = start + clicks([(flip, 605, 17), (flip+50, 551, 216)])
        if save:
            return (panel + clicks([(flip+100, 364, 82)]) +
                    f"flip:{flip+120}:key:x;flip:{flip+130}:key:enter;" +
                    clicks([(flip+170, 380, 296)]))
        return panel + clicks([(flip+100, 364, 108), (flip+140, 380, 272)])

    start = clicks([(980, 320, 200), (1130, 541, 245), (1180, 538, 297), (1350, 322, 423)])
    run("pause", ["--max-ticks", "5000", "--script-input", start +
                  "flip:1700:key:pause;flip:1790:shot:paused.png;flip:1990:shot:still.png;"
                  "flip:2030:key:pause;flip:2190:shot:resumed.png;flip:2290:quit"],
        [r"captured paused.png .*tick=596,", r"captured still.png .*tick=596,",
         r"captured resumed.png .*tick=916,"])
    load_screen = clicks([(980, 320, 100), (1380, 320, 252), (1620, 65, 132), (1740, 239, 426)])
    settings = r"Configured Instant Action: map=2ALASKA .*credits=15000 rigs=0 fog=0"
    move = clicks([(1480, 292, 202), (1510, 319, 245)])
    ui_flags = ["--max-ticks", "11000", "--script-input"]
    saved = run("menu", [*ui_flags, menu(start + move, 5850, True) +
                         "tick:10100:save:continuous.sav;flip:7990:quit"],
                [settings, r"saved tick=9240", "saved tick=10100"])
    local = output / "menu" / "save" / "darkx.sav"
    if not local.is_file():
        failures.append("menu filename")
    if args.compare_saves:
        other = args.compare_saves / "menu" / "save" / "darkx.sav"
        if other.read_bytes() != local.read_bytes():
            failures.append("Instant Action saves differ across platforms")
        shutil.copyfile(other, local)
    # A damaged slot sorting first must be skipped by the load menu.
    local.with_name("000-bad.sav").write_bytes(local.read_bytes()[:-1])
    loaded = run("menu", [*ui_flags, load_screen +
                          "tick:10100:save:resumed.sav;flip:7990:quit"],
                 [settings, r"replayed 9240 ticks \([1-9]", restored.replace("100", "9240"), "saved tick=10100"])
    if re.findall(r"saved tick=9240.*crc=(0x\w+)", saved) != re.findall(
            r"restored tick=9240.*crc=(0x\w+)", loaded):
        failures.append("menu checksum")
    uninterrupted, resumed = [output / "menu" / f"{n}.sav" for n in ("continuous", "resumed")]
    if not uninterrupted.is_file() or not resumed.is_file() or uninterrupted.read_bytes() != resumed.read_bytes():
        failures.append("continued simulation after menu load")

    # Actual build-panel clicks cover hit testing, tooltip drawing and local
    # queue changes that do not pass through the simulation order chain.
    production = (start + clicks([(1480, 292, 202), (1510, 479, 84)]) +
                  "flip:1530:move:322,143;" +
                  clicks([(1550, 322, 143), (1860, 328, 165), (1910, 479, 84),
                          (1950, 479, 84), (1990, 479, 84)]) +
                  "flip:2000:rclick:479,84;" + clicks([(2030, 479, 84), (2050, 479, 84)]))
    run("production", [*ui_flags, menu(production, 2060, True) +
                       "tick:5000:save:continuous.sav;tick:5020:quit"],
        [settings, "saved tick=1660 .*units=7 buildings=13", "saved tick=5000 .*units=24 buildings=15"])
    folder = output / "production"
    slot = folder / "save" / "darkx.sav"
    if args.compare_saves:
        other = args.compare_saves / "production" / "save" / "darkx.sav"
        if other.read_bytes() != slot.read_bytes():
            failures.append("production saves differ across platforms")
        shutil.copyfile(other, slot)
    run("production", [*ui_flags, load_screen + "tick:5000:save:resumed.sav;tick:5020:quit"],
        [settings, "replayed 1660 ticks", "restored tick=1660 .*units=7/7 buildings=13/13",
         "saved tick=5000 .*units=24 buildings=15"])
    if (folder / "continuous.sav").read_bytes() != (folder / "resumed.sav").read_bytes():
        failures.append("production queue after menu load")

    # Start one rig and queue four. Repeat, reorder and cancel one from
    # each UI, then compare several production cycles across a menu load.
    batch = (start + clicks([(1480, 292, 202), (1510, 479, 84)]) +
             "flip:1530:move:322,143;" + clicks([(1550, 322, 143), (1860, 328, 165)]) +
             "flip:1900:keydown:shift;" + clicks([(1910, 479, 84)]) +
             "flip:1920:keyup:shift;" + clicks([(1940, 55, 47), (1970, 221, 89)]) +
             "flip:1990:mousedown:40,89;flip:1995:move:40,130;flip:2000:mouseup:40,130;"
             "flip:2020:rclick:40,89;flip:2040:rclick:479,84;")
    run("batch", [*ui_flags, menu(batch, 2060, True) +
                  "tick:5000:save:continuous.sav;tick:5020:quit"], [settings, "saved tick=5000"])
    run("batch", [*ui_flags, load_screen + "tick:5000:save:resumed.sav;tick:5020:quit"],
        [settings, "restored tick=1660", "saved tick=5000"])
    folder = output / "batch"
    before = Snapshot(folder / "save" / "darkx.sav")
    edits = [struct.unpack("<iHBB", cmd) for cmd in before.commands(72)]
    require([e[2] for e in edits] == [0, 0, 0, 0, 7, 5, 6, 6], edits)
    require(edits[5][:2] == (2, 0) and len(before.commands(15)) == 1, edits)
    after = Snapshot(folder / "continuous.sav")
    # Only the initial order comes from the player. Factory starts are internal.
    produced = [u for key, u in after.units.items() if u[1] == 0 and key not in before.units]
    require(len(produced) > 3, "repeat did not replenish queue")
    require((folder / "continuous.sav").read_bytes() == (folder / "resumed.sav").read_bytes(),
            "batch production after menu load")

    # Timings use rendered flips during the shell because simulation ticks
    # start after the mission briefing. These match the combined English GOG data.
    campaigns = {
        "original": ([(1280, 320, 100), (1580, 320, 200), (6500, 254, 135),
                      (6940, 324, 432)], 7650),
        "expansion": ([(980, 320, 100), (1380, 320, 150), (3800, 200, 198),
                       (3900, 319, 202), (4300, 192, 390)], 5100),
    }
    for edition, (events, end) in campaigns.items():
        start = clicks(events) + f"flip:{end}:shot:mission.png;"
        actions = menu(start, end + 10, True) + f"flip:{end+330}:quit"
        flags = ["--original"] if edition == "original" else []
        name = f"campaign-{edition}"
        run(name, [*flags, "--max-ticks", "3000", "--script-input", actions],
            [f"edition={edition}", r"captured mission.png .*tick=[1-9]\d{3,}",
             r"smkFrames=[1-9]\d+", r"smkAudioBytes=[1-9]\d+", r"sfxStarted=[1-9]"])
        run(name, [*flags, "--max-ticks", "3000", "--script-input",
                   menu(clicks(events), end, False) + f"flip:{end+350}:quit"],
            [r"replayed [1-9]\d+ ticks", restored.replace("100", r"[1-9]\d+")])
        if not (output / name / "mission.png").is_file():
            failures.append(f"{name} screenshot")

    # Cold-load the original Freedom Guard save from the expansion shell.
    # Its tech level excludes even basic buildings with expansion definitions.
    # Produce a rig, select it and build a second Water Launch Pad.
    construct = (load_screen + clicks([(1850, 337, 225), (1880, 480, 84), (2150, 205, 239),
                                       (2180, 332, 299), (2250, 543, 85)]) +
                 "flip:2270:move:120,236;" + clicks([(2290, 120, 236)]))
    run("campaign-original", [*ui_flags, construct + "flip:2650:save:built.sav;flip:2660:quit"],
        ["edition=expansion", "restored tick=.*buildings=52/52", "saved tick=.*buildings=53"])

    play_imperium(run, output, clicks, "imperium-classic", ["--classic-pathfinding"], 11196)
    play_imperium(run, output, clicks, "imperium", [], 11124)

    # Move SH1's extraction zone near the start in a disposable profile.
    # Keep the real objective script, debrief, progress save and SH2 intact.
    profile = output / "progress"
    scenario = Path("dark/scenario/FIXED/SH1/SH1.scn")
    original = (args.data / scenario).read_bytes()
    zone = b"1925 r 2612 21 2868 235"
    require(original.count(zone) == 1, "Unexpected SH1 objective layout")
    (profile / scenario).parent.mkdir(parents=True)
    (profile / scenario).write_bytes(original.replace(zone, b"1925 r 1656 1920 1872 2160"))
    extract = clicks([(4480, 168, 162), (4520, 532, 436)])
    debrief = clicks([(4850, 225, 211), (5500, 197, 387), (6000, 401, 428), (6500, 402, 425)])
    run("progress", [*ui_flags, clicks(campaigns["expansion"][0]) + extract +
                     "flip:4800:shot:won.png;" + debrief +
                     "flip:6560:key:z;flip:6600:key:enter;flip:6900:quit"],
        [r"captured won.png .*tick=468\b"], env=dict(os.environ, DR_TEST_OUTCOME_DIALOG="1"))
    require((profile / "save/z.sav").is_file(), "Missing single-character campaign save")
    launch = clicks([(2240, 193, 216), (2350, 320, 202), (2800, 195, 385)])
    run("progress", [*ui_flags, load_screen + launch +
                     "tick:850:save:second.sav;flip:4000:quit"],
        ["saved tick=850 .*units=194 buildings=209"])
    require((profile / "second.sav").read_bytes()[16:20] == b"sh2\0", "SH2 did not unlock")

    # The bridge Options list handles selection independently of Load Saved Game.
    options = clicks([(980, 320, 100), (1380, 320, 200), (6500, 52, 242), (6800, 98, 149)])
    resume = clicks([(6900, 140, 357), (7400, 193, 216), (7510, 320, 202), (7960, 195, 385)])
    run("progress", [*ui_flags, options + "flip:6860:shot:preview.png;" + resume +
                     "tick:850:save:options.sav;flip:9200:quit"],
        ["captured preview.png", "saved tick=850 .*units=194 buildings=209"])
    require((profile / "options.sav").read_bytes()[16:20] == b"sh2\0", "Options did not restore SH2")

    if args.multiplayer:
        loopback(base, output, args.port)
    require(not failures, f"Failures: {failures}")


def play_imperium(run, output, clicks, name, options, victory_tick):
    """Win Raid on Alcine through the UI, then repeat the ending from a save."""
    def drag(flip, x, y, end_x, end_y, step=10):
        return (f"flip:{flip}:mousedown:{x},{y};flip:{flip+step}:move:{end_x},{end_y};"
                f"flip:{flip+2*step}:mouseup:{end_x},{end_y};")

    start = clicks([(1280, 320, 100), (1580, 320, 200), (6500, 385, 135), (6940, 197, 383)])
    # Produce two rigs, place the Training Facility and Assembly Plant.
    build = (clicks([(7090, 130, 135), (7110, 480, 84), (7130, 480, 84), (7340, 143, 228)]) +
             drag(7350, 112, 201, 155, 263, 5) + clicks([(7380, 480, 136)]) +
             "flip:7390:move:275,120;" + clicks([(7410, 275, 120)]) +
             "flip:7490:rclick:204,248;" + drag(7510, 113, 265, 200, 192, 5) +
             clicks([(7540, 541, 137)]) + "flip:7560:move:211,290;" + clicks([(7570, 211, 290)]))
    defend = (clicks([(7910, 275, 140)] + [(7930+i*9, 608, 87) for i in range(12)] +
                     [(8140, 220, 323)]) + "flip:8330:rclick:305,345;" +
              clicks([(8340, 225, 329)] + [(8370+i*12, 480, 135) for i in range(9)]) +
              "flip:8590:rclick:398,215;" + drag(8610, 189, 192, 410, 260) +
              clicks([(8650, 364, 380)]))
    # Move by minimap, center the camera and select the group at each pad.
    east = ("flip:9860:rclick:260,246;" + drag(9890, 110, 198, 431, 449) +
            clicks([(9940, 535, 402)]) + "flip:10620:rclick:536,403;flip:10680:rclick:536,403;" +
            clicks([(10730, 536, 403)]) + "flip:10790:move:65,115;" +
            drag(10840, 65, 115, 251, 312) + "flip:10875:move:273,238;" +
            clicks([(10890, 273, 238)]))
    south = (clicks([(11370, 499, 433)]) + "flip:12140:rclick:222,343;" +
             clicks([(12190, 499, 432)]) + "flip:12340:move:160,215;" +
             drag(12350, 160, 215, 310, 359) + "flip:12380:move:269,320;" +
             clicks([(12390, 269, 320)]))
    flags = [*options, "--original", "--max-ticks", "14000", "--script-input"]
    env = dict(os.environ, DR_TEST_OUTCOME_DIALOG="1")
    finish = ("tick:10900:save:checkpoint.sav;flip:12990:save:won.sav;flip:13090:shot:victory.png;" +
              clicks([(13140, 224, 209)]) + "flip:13450:shot:debrief.png;flip:13490:quit")
    run(name, [*flags, start + build + defend + east + south + finish],
        ["saved tick=10900", f"saved tick={victory_tick}", "captured victory.png", "captured debrief.png"], env=env)

    folder = output / name
    checkpoint = folder / "checkpoint.sav"
    won = (folder / "won.sav").read_bytes()
    # Settings start at byte 32. Check maxUnlockedMissionId, missionWon and
    # sideDcCompletedMask, so a defeat dialog cannot pass as victory.
    def progress(data):
        return struct.unpack_from("<ii4xH", data, 32 + 0x18)

    require(won[16:21] == b"m01i\0" and progress(checkpoint.read_bytes()) == (204, 0, 0)
            and progress(won) == (205, 1, 1), "Imperium mission progress did not advance")
    (folder / "save").mkdir(exist_ok=True)
    shutil.copyfile(checkpoint, folder / "save/resume.sav")
    load = clicks([(1280, 320, 100), (1580, 320, 252), (1850, 65, 132), (1980, 239, 426)])
    # Replay with the opposite preference. Earlier orders keep their timing.
    flags = ["--original", "--max-ticks", "14000", "--script-input"]
    if not options:
        flags.insert(0, "--classic-pathfinding")
    run(name, [*flags, load + "flip:2600:save:restored.sav;flip:2750:quit"],
        ["replayed 10900 ticks", "restored tick=10900", f"saved tick={victory_tick}"], env=env)
    require((folder / "restored.sav").read_bytes() == won, "Imperium victory differed after load")


def loopback(base, output, port, host_actions=None, host_aspect=None, icon_modes=None):
    processes = []
    states = []
    try:
        for role in ("host", "client"):
            profile = output / role
            profile.mkdir()
            if host_aspect or icon_modes:
                aspect = (host_aspect or "4:3") if role == "host" else "4:3"
                icons = f"StrategicIcons={icon_modes[role]}\n" if icon_modes else ""
                (profile / "modernized.ini").write_text(f"[Display]\nBattlefield={aspect}\n{icons}")
            state = profile / "state.json"
            states.append(state)
            flags = (["--mp-host", "--mp-loopback", "--mp-wait-peers", "2"] if role == "host"
                     else ["--mp-join", f"127.0.0.1:{port}", "--classic-pathfinding"])
            if role == "host" and host_actions:
                flags += ["--script-input", host_actions]
            with (profile / "output.log").open("wb") as stream:
                processes.append(subprocess.Popen(
                    [*base, "--user-dir", str(profile), "--max-ticks", "350", "--mp-test-orders",
                     "--mp-port", str(port), "--mp-no-upnp", "--mp-name", role,
                     "--mp-dump-state", str(state), *flags], stdout=stream, stderr=stream))
            if role == "host":
                time.sleep(1)
        for process in processes:
            require(process.wait(timeout=90) == 0, "Multiplayer process failed")
        for path in states:
            log = path.with_name("output.log").read_text(errors="replace")
            require("Leaked thread" not in log and "Tactics_Run returned cleanly" in log,
                    f"Unclean network shutdown in {path.parent}")
        host, client = [json.loads(path.read_text()) for path in states]
        for team, state in enumerate((host, client)):
            require(state["viewTeam"] == team and state["gameTick"] == 350 and
                    state["ordersIssuedMask"] == 7 and state["foosDesync"] == 0, str(state))
        require(host["teams"] == client["teams"], "Host and client team states differ")
        print("PASS loopback", flush=True)
    finally:
        for process in processes:
            if process.poll() is None:
                process.kill()
                process.wait()


if __name__ == "__main__":
    main()
