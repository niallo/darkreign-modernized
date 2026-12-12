"""Run opted-in installed-data tests against a native build or unpacked ZIP."""
import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import time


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

    def run(name, flags, checks, imported=None):
        profile = output / name
        profile.mkdir(exist_ok=True)
        if imported:
            shutil.copyfile(imported, profile / "imported.sav")
        command = [*base, "--turbo", "--user-dir", str(profile), *flags]
        log = profile / ("relaunch.log" if (profile / "output.log").exists() else "output.log")
        with log.open("wb") as stream:
            try:
                status = subprocess.run(command, stdout=stream, stderr=stream, timeout=150).returncode
            except subprocess.TimeoutExpired:
                status = "timed out"
        text = log.read_text(errors="replace")
        missing = [pattern for pattern in checks if not re.search(pattern, text)]
        if status or missing or "Tactics_Run returned cleanly" not in text:
            print(f"FAIL {name} exit={status} missing={missing} see {log}", flush=True)
            failures.append(name)
        else:
            print(f"PASS {name}", flush=True)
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

    for mode in ("buildings", "abilities"):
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
    panel = ("flip:980:mousedown:320,200;flip:983:mouseup:320,200;"
             "flip:1350:mousedown:322,423;flip:1353:mouseup:322,423;"
             "flip:1650:mousedown:605,17;flip:1653:mouseup:605,17;"
             "flip:1700:mousedown:551,216;flip:1703:mouseup:551,216;")
    save_ui = (panel + "flip:1750:mousedown:364,82;flip:1753:mouseup:364,82;"
               "flip:1770:key:x;flip:1780:key:enter;"
               "flip:1820:mousedown:380,296;flip:1823:mouseup:380,296;flip:1970:quit")
    load_ui = (panel + "flip:1750:mousedown:364,108;flip:1753:mouseup:364,108;"
               "flip:1790:mousedown:380,272;flip:1793:mouseup:380,272;flip:2000:quit")
    ui_flags = ["--max-ticks", "3000", "--script-input"]
    saved = run("menu", [*ui_flags, save_ui], [r"saved tick=[1-9]"])
    if not (output / "menu" / "save" / "darkx.sav").is_file():
        failures.append("menu filename")
    loaded = run("menu", [*ui_flags, load_ui], [r"restored tick=[1-9]"])
    if re.findall(r"saved tick=(\d+).*crc=(0x\w+)", saved) != re.findall(
            r"restored tick=(\d+).*crc=(0x\w+)", loaded):
        failures.append("menu checksum or tick")

    # Timings use rendered flips during the shell because simulation ticks
    # start after the mission briefing. These match the combined English GOG data.
    campaigns = {
        "original": ([(1280, 320, 100), (1580, 320, 200), (6500, 254, 135),
                      (6940, 324, 432)], 7650),
        "expansion": ([(980, 320, 100), (1380, 320, 150), (3800, 200, 198),
                       (3900, 319, 202), (4300, 192, 390)], 5100),
    }
    for edition, (events, end) in campaigns.items():
        actions = []
        for flip, x, y in events:
            actions.extend([f"flip:{flip}:mousedown:{x},{y}", f"flip:{flip+3}:mouseup:{x},{y}"])
        actions.extend([f"flip:{end}:shot:mission.png", f"flip:{end+20}:quit"])
        flags = ["--original"] if edition == "original" else []
        name = f"campaign-{edition}"
        run(name, [*flags, "--max-ticks", "3000", "--script-input", ";".join(actions)],
            [f"edition={edition}", r"captured mission.png .*tick=[1-9]\d{3,}",
             r"smkFrames=[1-9]\d+", r"smkAudioBytes=[1-9]\d+", r"sfxStarted=[1-9]"])
        if not (output / name / "mission.png").is_file():
            failures.append(f"{name} screenshot")

    if args.multiplayer:
        loopback(base, output, args.port)
    require(not failures, f"Failures: {failures}")


def loopback(base, output, port):
    processes = []
    states = []
    try:
        for role in ("host", "client"):
            profile = output / role
            profile.mkdir()
            state = profile / "state.json"
            states.append(state)
            flags = (["--mp-host", "--mp-loopback", "--mp-wait-peers", "2"] if role == "host"
                     else ["--mp-join", f"127.0.0.1:{port}"])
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
