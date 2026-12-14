"""Exercise display controls and save private presentation captures with English GOG data."""
import argparse
from configparser import ConfigParser
import os
from pathlib import Path
import struct
import subprocess
import tempfile


def click(flip, x, y):
    return f"flip:{flip}:mousedown:{x},{y};flip:{flip+3}:mouseup:{x},{y};"


def run(args, root, case, actions, size="1920x1080", config=""):
    profile = root / case
    profile.mkdir()
    ini = profile / "modernized.ini"
    if config:
        ini.write_text("[Display]\n" + config, encoding="ascii")
    with (profile / "game.log").open("wb") as log:
        subprocess.run([args.executable, "--headless", "--turbo", "--data-dir", args.data,
                        "--user-dir", profile, "--max-ticks", "2500", "--script-input", actions],
                       stdout=log, stderr=subprocess.STDOUT, check=True, timeout=60,
                       env=dict(os.environ, DR_CAPTURE_SIZE=size))
    report = (profile / "game.log").read_text(errors="replace")
    if "returned cleanly" not in report or "fallback:" in report:
        raise RuntimeError(profile)
    for action in actions.split(";"):
        if ":present:" in action:
            capture = profile / action.split(":")[-1]
            with capture.open("rb") as stream:
                width, height = struct.unpack(">II", stream.read(24)[16:])
            if f"{width}x{height}" != size:
                raise RuntimeError(f"{capture} has unexpected size {width}x{height}")
    print(case, flush=True)
    return profile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    parser.add_argument("data", type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    root = Path(tempfile.mkdtemp(prefix="dr-display-", dir=args.output)).resolve()
    print(root, flush=True)
    start = click(980, 320, 200) + click(1350, 322, 423)
    # The Build tab has buttons under the Options panel's Game Options link.
    match = (start + click(1480, 292, 202) + click(1510, 822, 87) + "flip:1570:shot:build.png;" +
             "flip:1640:key:pause;" + click(1700, 819, 17) + click(1760, 792, 82) + click(1790, 250, 130) +
             click(1795, 250, 290) + click(1800, 250, 310) + click(1805, 300, 350) + "flip:1810:present:options.png;" + click(1840, 300, 376) + "flip:1860:key:pause;flip:1900:quit")
    menu = click(980, 320, 44) + click(1080, 212, 165) + click(1100, 200, 185) + click(1110, 200, 293) + click(1120, 200, 320) + click(1125, 441, 324)
    for case, script, expected in [
        ("match", match, ("classic", "off", "classic")),
        ("shell", menu + "flip:1130:present:shell.png;" + click(1170, 440, 358) + "flip:1250:quit",
         ("classic", "subtle", "classic")),
        ("defaults", menu + click(1140, 130, 358) + click(1170, 440, 358) + "flip:1250:quit",
         ("auto", "off", "enhanced")),
        ("cancel", menu + click(1170, 280, 358) + "flip:1250:quit", None),
    ]:
        profile = run(args, root, case, script)
        ini = ConfigParser()
        if ini.read(profile / "modernized.ini"):
            assert ini["Display"]["StrategicIcons"] == ("Automatic" if case == "defaults" else "Always")
            assert ini["Display"]["RangeOverlay"] == ("Smart" if case == "defaults" else "Always")
            actual = ini["Display"]["ScalingMode"], ini["Display"]["CRTMode"], ini["Game"]["Pathfinding"]
        else:
            actual = None
        if actual != expected:
            raise RuntimeError(f"{case}: expected {expected}, read {actual}")
    # Preview narrower and wider layouts during a paused match. The dock
    # and input mapping must move together even before accepting the change.
    preview = (start + "flip:1640:key:pause;" + click(1700, 819, 17) + click(1760, 792, 82) +
               click(1780, 218, 350) + "flip:1800:shot:classic.png;" + click(1820, 220, 376) +
               "flip:1840:shot:cancel.png;" + click(1860, 792, 82) +
               click(1880, 218, 350) + click(1900, 218, 350) + "flip:1920:shot:wide10.png;" +
               click(1940, 100, 376) + "flip:1960:shot:defaults.png;" +
               click(1980, 218, 350) + click(2000, 218, 350) + click(2020, 320, 376) +
               "flip:2040:shot:accepted.png;flip:2060:quit")
    profile = run(args, root, "aspect", preview)
    for name, width in [("classic", 640), ("cancel", 854), ("wide10", 768),
                        ("defaults", 854), ("accepted", 768)]:
        with (profile / (name + ".png")).open("rb") as image:
            assert struct.unpack(">II", image.read(24)[16:]) == (width, 480), name
    ini = ConfigParser()
    ini.read(profile / "modernized.ini")
    assert ini["Display"]["Battlefield"] == "16:10"
    transition = (start + "flip:1500:move:300,270;flip:1520:wheel:-6;flip:1580:shot:start.png;" +
                  click(1610, 819, 17) + click(1660, 760, 266) + click(1740, 175, 209) +
                  "flip:2030:shot:again.png;" + click(2070, 819, 17) + click(2120, 760, 292) +
                  click(2190, 175, 209) + "flip:2390:shot:left.png;flip:2430:quit")
    profile = run(args, root, "restart", transition)
    log = (profile / "game.log").read_text()
    for name, width, span in [("start", 854, 896), ("again", 854, 448), ("left", 640, 448)]:
        assert any(f"captured {name}.png ({width}x480," in line and f"span={span}" in line
                   for line in log.splitlines()), name
    run(args, root, "network", click(980, 320, 150) + "flip:1150:present:direct.png;" +
        click(1200, 404, 441) + "flip:1360:present:back.png;flip:1400:quit")
    reference = None
    images = {}
    for scale, crt in [("auto", "off"), ("integer", "off"), ("classic", "off"), ("sharp", "off"),
                       ("sharp", "subtle"), ("sharp", "classic"), ("sharp", "strong")]:
        extra = ""
        if crt in ("off", "classic") and scale == "sharp":
            extra = ("flip:140:present:movie.png;flip:330:present:movie2.png;"
                     "flip:850:present:fade.png;flip:940:present:main.png;")
        case = scale + "-" + crt
        profile = run(args, root, case, extra + start +
                      "flip:1700:shot:logical.png;flip:1700:present:frame.png;flip:1730:quit",
                      config=f"ScalingMode={scale}\nCRTMode={crt}\n")
        if extra and (profile / "movie.png").read_bytes() == (profile / "movie2.png").read_bytes():
            raise RuntimeError(f"{case}: movie never changed")
        raw = (profile / "logical.png").read_bytes()
        if reference is not None and reference != raw:
            raise RuntimeError(f"{case}: logical framebuffer changed")
        reference = raw
        images[case] = (profile / "frame.png").read_bytes()
    if images["auto-off"] != images["sharp-off"] or len(set(images.values())) != 6:
        raise RuntimeError("Expected only Auto and Sharp to match at 1080p")
    for size in ["2560x1440", "3840x2160", "3024x1964", "3456x2234"]:
        run(args, root, size, start + "flip:1700:present:frame.png;flip:1730:quit", size,
            "CRTMode=classic\nCRTCurvature=0.6\n")
    print("PASS display menus, profile changes, logical parity and final output")


if __name__ == "__main__":
    main()
