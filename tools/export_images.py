"""Export the game's PCX pictures and EDY sprite blocks as PNG files in the gpm2x image folders.

The files go to GAME_FOLDER\\images by default, in the layout described in docs/IMAGES.md:

    images\\main3.png             replaces main3.pcx
    images\\news\\df0.png         replaces news\\df0.pcx
    images\\helm1\\0.png          replaces block 0 of helm1.edy
    images\\spons\\visor\\3.png    replaces block 3 of spons\\visor.edy

The pictures stay outside Git; this tool reads them from the player's copy of the game.

    python tools/export_images.py GPM2_FOLDER
    python tools/export_images.py GPM2_FOLDER --what portraits
    python tools/export_images.py GPM2_FOLDER --out SOME\\FOLDER --what backgrounds
"""
import argparse
import os
import re
import struct
import sys
import zlib
from pathlib import Path

# The block layouts of the game's picture sheets, the same as src/platform/image.c.
SHEETS = [
    ("helm1.edy", 0x1000, 64, 64, 78),
    ("compicon.edy", 0x400, 32, 32, 40),
    ("flagpics.edy", 0x800, 64, 32, 24),
    ("resulcar.edy", 0xF00, 128, 30, 13),
    ("redbloks.edy", 0x441, 33, 33, 29),
    ("racebutt.edy", 400, 20, 20, 100),
    ("tcars16a.edy", 64, 8, 8, 208),
    ("tcars16b.edy", 64, 8, 8, 208),
    ("sponpics.edy", 0x100, 16, 16, 3),
    ("spons/visor.edy", 5250, 105, 50, 26),
    ("spons/chin1.edy", 3744, 104, 36, 26),
    ("spons/topcrsh.edy", 1458, 81, 18, 26),
    ("spons/rearwing.edy", 1740, 87, 20, 26),
    ("spons/car_top1.edy", 2400, 20, 120, 26),
    ("spons/sidecar.edy", 999, 37, 27, 26),
    ("spons/legs_gen.edy", 999, 37, 27, 26),
    ("spons/tleftarm.edy", 720, 30, 24, 26),
    ("spons/bleftarm.edy", 756, 36, 21, 26),
    ("spons/shldr.edy", 693, 33, 21, 26),
    ("spons/brghtarm.edy", 950, 38, 25, 26),
    ("spons/sidecrsh.edy", 1100, 50, 22, 26),
    ("spons/fwings.edy", 3294, 61, 54, 26),
    ("spons/general.edy", 999, 37, 27, 26),
]
PALETTE_ONLY = {"dumgame.pcx", "dumrace.pcx"}
# draw_menu_strip reads the menu strip as 21 rows while its PCX header names 20.
ROWS_FOR = {"mtcstrip.pcx": 21}
HEADER_SIZE = 128


def png_chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xFFFFFFFF)


def write_indexed_png(path, width, height, pixels, palette):
    """Write an 8-bit palette PNG. Palette index 0 is transparent; palette is 768 RGB bytes."""
    if len(pixels) != width * height:
        raise ValueError("pixel count does not match size")
    raw = bytearray()
    for row in range(height):
        raw.append(0)
        raw.extend(pixels[row * width:(row + 1) * width])
    header = struct.pack(">IIBBBBB", width, height, 8, 3, 0, 0, 0)
    data = b"\x89PNG\r\n\x1a\n"
    data += png_chunk(b"IHDR", header)
    data += png_chunk(b"PLTE", bytes(palette[:768]))
    data += png_chunk(b"tRNS", b"\x00")  # palette index 0 is see-through, the rest are opaque
    data += png_chunk(b"IDAT", zlib.compress(bytes(raw), 6))
    data += png_chunk(b"IEND", b"")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)


def display_palette(pcx_palette):
    """The colours the game shows for palette indices: 10..244 as in the PCX, 255 white, 0 transparent."""
    palette = bytearray(768)
    if pcx_palette is not None:
        palette[10 * 3:245 * 3] = pcx_palette[10 * 3:245 * 3]
    palette[255 * 3:255 * 3 + 3] = b"\xff\xff\xff"
    return palette


def read_pcx(path, rows=None):
    data = path.read_bytes()
    if len(data) < HEADER_SIZE + 768:
        raise ValueError("too short for a PCX picture")
    header = data[:HEADER_SIZE]
    if header[0] != 0x0A:
        raise ValueError("not a PCX picture")
    width = struct.unpack("<H", header[0x42:0x44])[0]
    ymin, ymax = struct.unpack("<HH", header[8:12])
    # The game draws ymax rows for page pictures (it calls the field at offset 10 the height); the last row of the
    # file is not used. A few pictures, such as the menu strip, are drawn by a function with a height of its own.
    height = ymax if rows is None else rows
    if width < 1 or width > 640 or height < 1 or height > ymax + 1 or ymax > 480:
        raise ValueError("unsupported PCX size %dx%d" % (width, ymax))
    palette = data[-768:] if len(data) >= 769 and data[-769] == 0x0C else None
    if palette is None:
        raise ValueError("no PCX palette")
    start = HEADER_SIZE
    end = len(data) - 769 if data[-769] == 0x0C else len(data)
    pixels = bytearray(width * height)
    pos = start
    for row in range(height):
        columns = 0
        row_start = row * width
        while columns < width:
            if pos >= end:
                raise ValueError("PCX data ends early")
            byte = data[pos]
            pos += 1
            if (byte & 0xC0) == 0xC0:
                run = byte & 0x3F
                if pos >= end:
                    raise ValueError("PCX data ends early")
                value = data[pos]
                pos += 1
                if run == 0:
                    continue
                if columns + run > width:
                    run = width - columns
                pixels[row_start + columns:row_start + columns + run] = bytes([value]) * run
                columns += run
            else:
                pixels[row_start + columns] = byte
                columns += 1
    return width, height, bytes(pixels), palette


def find_game_file(folder, name):
    direct = folder / name
    if direct.is_file():
        return direct
    wanted = name.lower()
    for directory, _dirs, files in os.walk(folder):
        for file in files:
            if file.lower() == wanted:
                return Path(directory) / file
    return None


def read_reference_palette(folder, explicit):
    if explicit is not None:
        path = Path(explicit)
        data = path.read_bytes()
        if len(data) >= 768:
            palette = data[-768:]
            if any(palette[10 * 3:245 * 3]):
                return palette
        raise ValueError("no palette of 768 bytes in %s" % path)
    for name in ("dumgame.pcx", "main3.pcx", "custom.pcx", "gpmtitle.pcx"):
        path = find_game_file(folder, name)
        if path is None:
            continue
        try:
            _width, _height, _pixels, palette = read_pcx(path)
            return palette
        except ValueError:
            pass
    raise ValueError("no reference PCX palette found; pass --palette FILE")


def export_pcx(folder, out_folder, selection):
    count = 0
    for directory, _dirs, files in os.walk(folder):
        if Path(directory).resolve() == out_folder.resolve():
            continue
        for name in files:
            if not name.lower().endswith(".pcx"):
                continue
            source = Path(directory) / name
            relative = source.relative_to(folder).as_posix()
            lower = relative.lower()
            if lower in PALETTE_ONLY:
                continue
            is_portrait = re.fullmatch(r"news/df\d+\.pcx", lower) is not None
            if selection == "portraits" and not is_portrait:
                continue
            if selection == "backgrounds" and is_portrait:
                continue
            try:
                width, height, pixels, palette = read_pcx(source, ROWS_FOR.get(lower))
            except ValueError as problem:
                print("skip %s: %s" % (relative, problem), file=sys.stderr)
                continue
            target = out_folder / (lower[:-4] + ".png")
            write_indexed_png(target, width, height, pixels, display_palette(palette))
            count += 1
    return count


def export_edy(folder, out_folder, selection, reference_palette):
    count = 0
    palette = display_palette(reference_palette)
    for sheet, block_size, width, height, blocks in SHEETS:
        if selection == "portraits" and sheet != "helm1.edy":
            continue
        source = find_game_file(folder, sheet)
        if source is None:
            continue
        data = source.read_bytes()
        stem = sheet[:-4].lower()
        for index in range(blocks):
            start = index * block_size
            block = data[start:start + block_size]
            if len(block) < block_size:
                break
            target = out_folder / stem / ("%d.png" % index)
            write_indexed_png(target, width, height, block, palette)
            count += 1
    return count


def main(argv=None):
    parser = argparse.ArgumentParser(description="Export GPM2 PCX pictures and EDY sprite blocks as PNG files.")
    parser.add_argument("folder", nargs="?", help="the game folder (default: GPM2_FOLDER or .)")
    parser.add_argument("--out", help="output folder (default: GAME_FOLDER/images)")
    parser.add_argument("--what", choices=("all", "pcx", "edy", "portraits", "backgrounds"), default="all",
                        help="what to export (default: all)")
    parser.add_argument("--palette", help="a PCX file whose palette colours the EDY blocks (default: dumgame.pcx)")
    args = parser.parse_args(argv)
    folder = Path(args.folder or os.environ.get("GPM2_FOLDER") or ".").resolve()
    if not folder.is_dir():
        parser.error("not a folder: %s" % folder)
    out_folder = Path(args.out).resolve() if args.out else folder / "images"
    pcx_count = edy_count = 0
    if args.what in ("all", "pcx", "portraits", "backgrounds"):
        pcx_count = export_pcx(folder, out_folder, args.what)
    if args.what in ("all", "edy", "portraits"):
        reference = read_reference_palette(folder, args.palette)
        edy_count = export_edy(folder, out_folder, args.what, reference)
    print("wrote %d PNG files of PCX pictures and %d of EDY blocks to %s" % (pcx_count, edy_count, out_folder))
    return 0


if __name__ == "__main__":
    sys.exit(main())
