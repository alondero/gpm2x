"""Save pictures of the modern interface: start the game, go through its pages as a script says, stop it.

    python tools/ui_tour.py SCRIPT [--output build/tour] [--size 1280x720]

tests/ui_tour.c lists what a script can say, and tests/tours/ has some. The game folder comes from GPM2_FOLDER; use a copy.
The pictures show the original artwork: keep them out of Git.
"""
import argparse
import bisect
import os
import shutil
import signal
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def name_addresses(lines):
    """Lines that are only an address get the function it lies in."""
    if not any(line.startswith("  0x") for line in lines) or not shutil.which("llvm-nm"):
        return lines
    symbols = []
    for line in subprocess.run(["llvm-nm", str(ROOT / "build/ui_tour.exe")], capture_output=True, text=True).stdout.splitlines():
        address, kind, name = line.split()
        if kind in "tT":
            symbols.append((int(address, 16), name))
    symbols.sort()
    named = []
    for line in lines:
        if line.startswith("  0x"):
            place = bisect.bisect_right(symbols, (int(line, 16), "~")) - 1
            line += "  " + symbols[place][1] if place >= 0 else ""
        named.append(line)
    return named


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("script", type=Path)
    parser.add_argument("--output", type=Path, default=ROOT / "build/tour")
    parser.add_argument("--size", default="1280x720", help="of the window at the start")
    parser.add_argument("--option", action="append", default=[], metavar="SECTION.NAME=VALUE")
    parser.add_argument("--seconds", type=int, default=240, help="stop it after this time")
    arguments = parser.parse_args()
    output = arguments.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    options = output / "gpm2x.ini"
    sections = {}
    for option in ["display.remember_places=0", "sound.mixer=0"] + arguments.option:
        name, value = option.split("=", 1)
        section, key = name.split(".", 1)
        sections.setdefault(section, {})[key] = value
    options.write_text("".join("[%s]\n%s" % (name, "".join("%s=%s\n" % line for line in lines.items()))
                               for name, lines in sections.items()))
    script = output / "script.txt"
    script.write_text("size %s\n" % arguments.size.replace("x", " ") + arguments.script.read_text())
    command = [str(ROOT / "build/ui_tour.exe"), str(script), str(output)]
    variables = dict(os.environ, GPM2X_INI=str(options), GPM2_FOLDER=os.environ.get("GPM2_FOLDER", str(ROOT / "build/GPM2")))
    if os.name != "nt":
        variables["WINEDEBUG"] = "-all"
        variables.pop("TMPDIR", None)  # Wine crashes when it is set (docs/CLOUD.md)
        for name in ("GPM2X_INI", "GPM2_FOLDER"):
            variables[name] = "Z:" + variables[name]
        command = ["xvfb-run", "-a", "-s", "-screen 0 3840x2160x24", "wine", command[0], "Z:" + str(script), "Z:" + str(output)]
    if os.name != "nt" and not shutil.which("wine"):
        raise SystemExit("wine is missing; see docs/CLOUD.md")
    # A crash leaves Wine's debugger behind, which holds the output open: write to a file, and end all that was started here.
    log = output / "tour.log"
    with log.open("wb") as target:
        tour = subprocess.Popen(command, env=variables, stdout=target, stderr=subprocess.STDOUT, start_new_session=os.name != "nt")
        try:
            result = tour.wait(arguments.seconds)
        except subprocess.TimeoutExpired:
            result = "stopped after %d seconds" % arguments.seconds
            if os.name == "nt":
                tour.kill()
            else:
                os.killpg(tour.pid, signal.SIGKILL)
    lines = name_addresses(log.read_text(errors="replace").splitlines())
    print("\n".join(line for line in lines if not line.startswith("ALSA ")))
    if result != 0:
        print(result)
    return 0 if result == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
