"""Start gpm2x, save pictures of its windows after so many seconds, press keys or the mouse in between, and stop it.

    python tools/run_game.py 2,6 --output build/shots
    python tools/run_game.py 3,5 --do 4:click:320,200 --do 4.5:key:27

The game folder comes from GPM2_FOLDER, else from ../gpm2-decomp/GPM2. Exit code 1 means that the game ended or hung.
Saves go into the game folder, so point it to a copy when a test saves. Pictures show the original artwork: keep them out of Git.
"""
import argparse
import ctypes
import os
import struct
import subprocess
import sys
import time
import zlib
from ctypes import wintypes
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
user, gdi = ctypes.windll.user32, ctypes.windll.gdi32
for function in (user.GetDC, gdi.CreateCompatibleDC, gdi.CreateCompatibleBitmap, gdi.SelectObject):
    function.restype = ctypes.c_void_p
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


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("seconds", help="when to take pictures, such as 2,6")
    parser.add_argument("--do", action="append", default=[], metavar="SECOND:ACTION",
                        help="click:X,Y inside the window, or key:NUMBER of a virtual key")
    parser.add_argument("--output", type=Path, default=ROOT / "build/shots")
    parser.add_argument("--program", type=Path, default=ROOT / "build/gpm2x.exe")
    arguments = parser.parse_args(argv)
    plan = [(float(second), None) for second in arguments.seconds.split(",")]
    plan += [(float(text.split(":", 1)[0]), text.split(":", 1)[1]) for text in arguments.do]
    folder = os.environ.get("GPM2_FOLDER") or str(ROOT.parent / "gpm2-decomp/GPM2")
    arguments.output.mkdir(parents=True, exist_ok=True)
    game = subprocess.Popen([str(arguments.program)], env=dict(os.environ, GPM2_FOLDER=folder))
    start, hung = time.monotonic(), False
    try:
        for second, action in sorted(plan, key=lambda step: step[0]):
            while time.monotonic() - start < second and game.poll() is None:
                time.sleep(0.02)
            if game.poll() is not None:
                print("%5.1f the game ended with code 0x%08x" % (time.monotonic() - start, game.returncode & 0xFFFFFFFF))
                return 1
            if action:
                act(game.pid, action)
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


if __name__ == "__main__":
    sys.exit(main())
