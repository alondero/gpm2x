"""The image exporter reads the PCX and EDY pictures of a game folder and writes the PNG files the game looks for."""
import struct
import sys
import tempfile
import unittest
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import export_images  # noqa: E402


def rle(data):
    out = bytearray()
    at = 0
    while at < len(data):
        value = data[at]
        run = 1
        while at + run < len(data) and run < 63 and data[at + run] == value:
            run += 1
        if run > 1 or value >= 0xC0:
            out.extend((0xC0 | run, value))
        else:
            out.append(value)
        at += run
    return bytes(out)


def write_pcx(path, width, rows, palette, pixel=10):
    header = bytearray(128)
    header[0], header[1], header[2], header[3] = 0x0A, 5, 1, 8
    struct.pack_into("<HHHH", header, 4, 0, 0, width - 1, rows - 1)
    header[65] = 1
    struct.pack_into("<H", header, 66, width)
    data = bytes(header)
    for _row in range(rows):
        data += rle(bytes([pixel]) * width)
    data += b"\x0c" + bytes(palette)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)


def read_png(path):
    data = path.read_bytes()
    assert data[:8] == b"\x89PNG\r\n\x1a\n"
    at, chunks = 8, {}
    while at < len(data):
        length = struct.unpack(">I", data[at:at + 4])[0]
        kind = data[at + 4:at + 8]
        body = data[at + 8:at + 8 + length]
        chunks[kind] = body
        at += 12 + length
    width, height, depth, colour = struct.unpack(">IIBB", chunks[b"IHDR"][:10])
    rows = []
    raw = zlib.decompress(chunks[b"IDAT"])
    for y in range(height):
        line = raw[y * (width + 1):(y + 1) * (width + 1)]
        assert line[0] == 0
        rows.append(line[1:])
    return width, height, depth, colour, chunks, rows


class ExportImages(unittest.TestCase):
    def test_export_and_selection(self):
        palette = bytearray(768)
        palette[10 * 3:10 * 3 + 3] = bytes((10, 20, 30))
        palette[255 * 3:255 * 3 + 3] = b"\xff\xff\xff"
        with tempfile.TemporaryDirectory() as folder:
            game = Path(folder, "game")
            write_pcx(game / "MAIN3.PCX", 4, 4, palette)
            write_pcx(game / "DUMGAME.PCX", 4, 5, palette)
            write_pcx(game / "NEWS" / "DF0.PCX", 4, 4, palette)
            write_pcx(game / "MTCSTRIP.PCX", 640, 21, palette)
            (game / "HELM1.EDY").write_bytes(bytes([10]) * 0x1000)

            self.assertEqual(export_images.main([str(game)]), 0)
            images = game / "images"
            width, height, depth, colour, chunks, rows = read_png(images / "main3.png")
            self.assertEqual((width, height, depth, colour), (4, 3, 8, 3))
            self.assertIn(b"tRNS", chunks)
            self.assertEqual(chunks[b"tRNS"], b"\x00")
            self.assertEqual(chunks[b"PLTE"][255 * 3:255 * 3 + 3], b"\xff\xff\xff")
            self.assertEqual(rows[0], bytes([10]) * 4)
            self.assertFalse((images / "dumgame.png").exists())
            width, height, _depth, _colour, _chunks, _rows = read_png(images / "news" / "df0.png")
            self.assertEqual((width, height), (4, 3))
            width, height, _depth, _colour, _chunks, _rows = read_png(images / "mtcstrip.png")
            self.assertEqual((width, height), (640, 21))
            width, height, _depth, colour, _chunks, _rows = read_png(images / "helm1" / "0.png")
            self.assertEqual((width, height, colour), (64, 64, 3))

            portraits = Path(folder, "portraits")
            self.assertEqual(export_images.main([str(game), "--out", str(portraits), "--what", "portraits"]), 0)
            self.assertTrue((portraits / "news" / "df0.png").exists())
            self.assertTrue((portraits / "helm1" / "0.png").exists())
            self.assertFalse((portraits / "main3.png").exists())

            backgrounds = Path(folder, "backgrounds")
            self.assertEqual(export_images.main([str(game), "--out", str(backgrounds), "--what", "backgrounds"]), 0)
            self.assertTrue((backgrounds / "main3.png").exists())
            self.assertTrue((backgrounds / "mtcstrip.png").exists())
            self.assertFalse((backgrounds / "helm1" / "0.png").exists())


if __name__ == "__main__":
    unittest.main()
