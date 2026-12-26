"""Start gpm2x, save pictures of its windows after so many seconds, press keys or the mouse in between, and stop it.

    python tools/run_game.py 2,6 --output build/shots
    python tools/run_game.py 3,5 --do 4:click:320,200 --do 4.5:key:27
    python tools/run_game.py 3 --option display.scale=200 --option sound.mixer=0

The game folder comes from GPM2_FOLDER, else from ../gpm2-decomp/GPM2. Exit code 1 means that the game ended or hung.
The options come from a new gpm2x.ini in the output folder, not from the player's: the defaults (docs/OPTIONS.md) but for a
window of the original size, so that places in the window are those of the pictures.
On Linux the game runs in Wine on a screen that nobody sees. A picture shows that whole screen, and a game that hangs is
not noticed there. Without the files of the game, the picture shows its message that they are missing.
Saves go into the game folder, so point it to a copy when a test saves. Pictures show the original artwork: keep them out of Git.
"""
import argparse
import configparser
import ctypes
import os
import shutil
import struct
import subprocess
import sys
import time
import zlib
from ctypes import wintypes
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WINDOWS = os.name == "nt"
if WINDOWS:
    user, gdi = ctypes.windll.user32, ctypes.windll.gdi32
    user.SetProcessDPIAware()
    for function in (user.GetDC, gdi.CreateCompatibleDC, gdi.CreateCompatibleBitmap, gdi.SelectObject):
        function.restype = ctypes.c_void_p
# Windows numbers of keys that have another name on Linux; letters and digits are the same.
LINUX_KEYS = {8: "BackSpace", 9: "Tab", 13: "Return", 27: "Escape", 32: "space", 37: "Left", 38: "Up", 39: "Right",
              40: "Down", 16: "shift", 17: "ctrl", **{111 + number: "F%d" % number for number in range(1, 13)}}
WM_KEYDOWN, WM_KEYUP, WM_MOUSEMOVE, WM_LBUTTONDOWN, WM_LBUTTONUP = 0x100, 0x101, 0x200, 0x201, 0x202
SRCCOPY = 0x00CC0020


def windows(pid):
    """[(handle, class, title, (0, 0, width, height), hung)] without sending the program anything it must answer."""
    found = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def visit(handle, _):
        owner = wintypes.DWORD()
        user.GetWindowThreadProcessId(handle, ctypes.byref(owner))
        if owner.value == pid and user.IsWindowVisible(handle):
            kind, title, box = ctypes.create_unicode_buffer(80), ctypes.create_unicode_buffer(200), wintypes.RECT()
            user.GetClassNameW(handle, kind, 80)
            user.InternalGetWindowText(handle, title, 200)
            user.GetClientRect(handle, ctypes.byref(box))
            found.append((handle, kind.value, title.value, (box.left, box.top, box.right, box.bottom),
                          bool(user.IsHungAppWindow(handle))))
        return True

    user.EnumWindows(visit, 0)
    return found


def png(width, height, rows):
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(b"".join(b"\0" + row for row in rows))) + chunk(b"IEND", b""))


def picture(handle, box):
    """What the program drew into its window, without the frame, as PNG bytes."""
    width, height = box[2] - box[0], box[3] - box[1]
    source = user.GetDC(wintypes.HWND(handle))
    memory = gdi.CreateCompatibleDC(wintypes.HDC(source))
    bitmap = gdi.CreateCompatibleBitmap(wintypes.HDC(source), width, height)
    gdi.SelectObject(wintypes.HDC(memory), wintypes.HANDLE(bitmap))
    gdi.BitBlt(wintypes.HDC(memory), 0, 0, width, height, wintypes.HDC(source), 0, 0, SRCCOPY)
    header = struct.pack("<IiiHHIIiiII", 40, width, -height, 1, 32, 0, 0, 0, 0, 0, 0) + bytes(16)
    pixels = ctypes.create_string_buffer(width * height * 4)
    gdi.GetDIBits(wintypes.HDC(memory), wintypes.HANDLE(bitmap), 0, height, pixels, ctypes.create_string_buffer(header), 0)
    user.ReleaseDC(wintypes.HWND(handle), wintypes.HDC(source))
    gdi.DeleteDC(wintypes.HDC(memory))
    gdi.DeleteObject(wintypes.HANDLE(bitmap))
    data = pixels.raw
    rows = []
    for y in range(height):
        line = data[y * width * 4:(y + 1) * width * 4]
        row = bytearray(width * 3)
        row[0::3], row[1::3], row[2::3] = line[2::4], line[1::4], line[0::4]
        rows.append(bytes(row))
    return png(width, height, rows)


def act(pid, action):
    kind, _, value = action.partition(":")
    top = windows(pid)
    if not top:
        return
    handle = wintypes.HWND(top[0][0])
    if kind == "click":
        x, y = (int(part) for part in value.split(","))
        place = wintypes.LPARAM(y << 16 | x)
        for message, buttons in ((WM_MOUSEMOVE, 0), (WM_LBUTTONDOWN, 1), (WM_LBUTTONUP, 0)):
            user.PostMessageW(handle, message, wintypes.WPARAM(buttons), place)
    elif kind == "key":
        user.PostMessageW(handle, WM_KEYDOWN, wintypes.WPARAM(int(value)), wintypes.LPARAM(1))
        user.PostMessageW(handle, WM_KEYUP, wintypes.WPARAM(int(value)), wintypes.LPARAM(1))
    else:
        raise SystemExit("unknown action %s" % action)


def linux_windows():
    """The numbers of the windows on the screen, the newest last."""
    found = subprocess.run(["xdotool", "search", "--onlyvisible", "--name", "."], capture_output=True, text=True)
    return found.stdout.split()


def linux_act(action):
    kind, _, value = action.partition(":")
    top = linux_windows()
    if not top:
        return
    if kind == "click":
        x, y = value.split(",")
        command = ["mousemove", "--window", top[-1], x, y, "click", "1"]
    elif kind == "key":
        command = ["key", "+".join(LINUX_KEYS.get(int(key)) or chr(int(key)).lower() for key in value.split("+"))]
    elif kind == "drag":
        x, y, to_x, to_y = value.split(",")
        command = ["mousemove", x, y, "mousedown", "1", "mousemove", to_x, to_y, "sleep", "0.2", "mouseup", "1"]
    else:
        raise SystemExit("unknown action %s" % action)
    subprocess.run(["xdotool", *command], check=True)


def wine_name(path):
    return "Z:" + str(Path(path).resolve()).replace("/", "\\")


def write_options(path, lines):
    options = configparser.ConfigParser()
    for line in lines:
        name, _, value = line.partition("=")
        section, _, key = name.partition(".")
        if not options.has_section(section):
            options.add_section(section)
        options.set(section, key, value)
    with path.open("w") as file:
        options.write(file, space_around_delimiters=False)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("seconds", help="when to take pictures, such as 2,6")
    parser.add_argument("--do", action="append", default=[], metavar="SECOND:ACTION",
                        help="click:X,Y inside the window, or key:NUMBER of a virtual key; only on Linux key:17+83 (Ctrl+S) "
                             "and drag:X,Y,X,Y on the screen")
    parser.add_argument("--option", action="append", default=[], metavar="SECTION.KEY=VALUE", help="a line of gpm2x.ini")
    parser.add_argument("--screen", default="1024x768", help="size of the unseen screen on Linux")
    parser.add_argument("--desktop", action="store_true", help="run the window manager openbox as well, for focus and frames")
    parser.add_argument("--keep-options", action="store_true", help="go on with the gpm2x.ini of the run before")
    parser.add_argument("--output", type=Path, default=ROOT / "build/shots")
    parser.add_argument("--program", type=Path, default=ROOT / "build/gpm2x.exe")
    arguments = parser.parse_args(argv)
    arguments.output.mkdir(parents=True, exist_ok=True)
    if not WINDOWS and "GPM2X_SCREEN" not in os.environ:
        missing = [name for name in ("wine", "xvfb-run", "import", "xdotool") if not shutil.which(name)]
        if missing:
            raise SystemExit("missing: %s. Run: sudo bash tools/cloud/setup.sh (docs/CLOUD.md)" % ", ".join(missing))
        return subprocess.run(["xvfb-run", "-a", "-s", "-screen 0 %sx24" % arguments.screen, sys.executable, __file__,
                               *(sys.argv[1:] if argv is None else argv)], env=dict(os.environ, GPM2X_SCREEN="1")).returncode
    plan = [(float(second), None) for second in arguments.seconds.split(",")]
    plan += [(float(text.split(":", 1)[0]), text.split(":", 1)[1]) for text in arguments.do]
    folder = os.environ.get("GPM2_FOLDER") or str(ROOT.parent / "gpm2-decomp/GPM2")
    settings = (arguments.output / "gpm2x.ini").resolve()
    if not arguments.keep_options or not settings.exists():
        write_options(settings, ["display.scale=100", *arguments.option])
    desktop = None
    if WINDOWS:
        game = subprocess.Popen([str(arguments.program)], env=dict(os.environ, GPM2_FOLDER=folder, GPM2X_INI=str(settings)))
    else:
        # Wine shows the files of Linux as drive Z. It crashes when TMPDIR is set (cmake/linux.cmake).
        variables = dict(os.environ, GPM2_FOLDER=wine_name(folder), GPM2X_INI=wine_name(settings),
                         WINEDEBUG=os.environ.get("WINEDEBUG", "-all"))
        variables.pop("TMPDIR", None)
        if arguments.desktop:
            desktop = subprocess.Popen(["openbox"], stderr=subprocess.DEVNULL)
            time.sleep(0.5)
        game = subprocess.Popen(["wine", str(arguments.program)], env=variables)
    start, hung = time.monotonic(), False
    try:
        for second, action in sorted(plan, key=lambda step: step[0]):
            while time.monotonic() - start < second and game.poll() is None:
                time.sleep(0.02)
            if game.poll() is not None:
                print("%5.1f the game ended with code 0x%08x" % (time.monotonic() - start, game.returncode & 0xFFFFFFFF))
                return 1
            if action:
                act(game.pid, action) if WINDOWS else linux_act(action)
                continue
            if not WINDOWS:
                target = arguments.output / ("%g.png" % second)
                subprocess.run(["import", "-window", "root", str(target)], check=True)
                print("%5.1f %d windows -> %s" % (second, len(linux_windows()), target))
                continue
            for number, (handle, kind, title, box, stuck) in enumerate(windows(game.pid)):
                target = arguments.output / ("%s-%d.png" % (("%g" % second), number))
                target.write_bytes(picture(handle, box))
                hung = hung or stuck
                print("%5.1f %s [%s] %dx%d%s -> %s" % (second, title, kind, box[2] - box[0], box[3] - box[1],
                                                     " HUNG" if stuck else "", target))
        return 1 if hung else 0
    finally:
        if game.poll() is None:
            game.kill()
        if desktop:
            desktop.kill()


if __name__ == "__main__":
    sys.exit(main())
