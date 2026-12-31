"""Turn the fonts and icons of the modern interface (assets/) into a C file and its header, for the build.

    python tools/ui_assets.py build/ui_assets.c build/ui_assets.h

A font goes in as it is. An icon is a picture of lines in SVG, 24 by 24, from Lucide (assets/icons/LICENSE); its curves
become short straight lines, in hundredths of a unit. Needs nothing beside Python.
"""
import math
import re
import sys
import xml.etree.ElementTree as ElementTree
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
UNIT = 100
NUMBER = re.compile(r"[-+]?(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?")
VALUES = {"M": 2, "L": 2, "H": 1, "V": 1, "C": 6, "S": 4, "Q": 4, "T": 2, "A": 7, "Z": 0}


def tokens(text):
    """[(letter, [numbers])]. The two flags of an arc may stand together without a space."""
    found = []
    for letter, rest in re.findall(r"([MmLlHhVvCcSsQqTtAaZz])([^MmLlHhVvCcSsQqTtAaZz]*)", text):
        numbers, place = [], 0
        while True:
            while place < len(rest) and rest[place] in " ,\n\t\r":
                place += 1
            if place >= len(rest):
                break
            if letter in "Aa" and len(numbers) % 7 in (3, 4):
                numbers.append(float(rest[place]))
                place += 1
                continue
            match = NUMBER.match(rest, place)
            numbers.append(float(match.group()))
            place = match.end()
        count = VALUES[letter.upper()]
        if count == 0:
            found.append((letter, []))
        for start in range(0, len(numbers), count or 1):
            found.append((letter, numbers[start:start + count]))
            letter = {"M": "L", "m": "l"}.get(letter, letter)
    return found


def curve(points, steps=10):
    """Points on a Bezier curve, without the first."""
    result = []
    for step in range(1, steps + 1):
        share, row = step / steps, list(points)
        while len(row) > 1:
            row = [(a[0] + (b[0] - a[0]) * share, a[1] + (b[1] - a[1]) * share) for a, b in zip(row, row[1:])]
        result.append(row[0])
    return result


def arc(start, rx, ry, turn, large, sweep, end):
    """Points on an arc of an ellipse, as the SVG standard works it out (F.6.5)."""
    if start == end or rx == 0 or ry == 0:
        return [end]
    rx, ry, turn = abs(rx), abs(ry), math.radians(turn)
    cos, sin = math.cos(turn), math.sin(turn)
    dx, dy = (start[0] - end[0]) / 2, (start[1] - end[1]) / 2
    x, y = cos * dx + sin * dy, -sin * dx + cos * dy
    grow = x * x / (rx * rx) + y * y / (ry * ry)
    if grow > 1:
        rx, ry = rx * math.sqrt(grow), ry * math.sqrt(grow)
    below = rx * rx * y * y + ry * ry * x * x
    factor = math.sqrt(max(0, (rx * rx * ry * ry - below) / below)) * (-1 if large == sweep else 1)
    cx, cy = factor * rx * y / ry, -factor * ry * x / rx
    first = math.atan2((y - cy) / ry, (x - cx) / rx)
    span = math.atan2((-y - cy) / ry, (-x - cx) / rx) - first
    if sweep and span < 0:
        span += 2 * math.pi
    elif not sweep and span > 0:
        span -= 2 * math.pi
    steps = max(2, math.ceil(abs(span) / (math.pi / 10)))
    middle = (start[0] + end[0]) / 2, (start[1] + end[1]) / 2
    result = []
    for step in range(1, steps + 1):
        angle = first + span * step / steps
        px, py = rx * math.cos(angle) + cx, ry * math.sin(angle) + cy
        result.append((cos * px - sin * py + middle[0], sin * px + cos * py + middle[1]))
    return result


def path_lines(text):
    lines, line, here, control, last = [], [], (0.0, 0.0), None, ""
    for letter, values in tokens(text):
        kind, base = letter.upper(), here if letter.islower() else (0.0, 0.0)
        pairs = [(values[i] + base[0], values[i + 1] + base[1]) for i in range(0, len(values) - 1, 2)] if kind in "MLCSQT" else []
        if kind == "M":
            if len(line) > 1:
                lines.append(line)
            line = [pairs[0]]
        elif kind == "Z":
            line.append(line[0])
            lines.append(line)
            line = [line[0]]
        elif kind == "H":
            line.append((values[0] + base[0], here[1]))
        elif kind == "V":
            line.append((here[0], values[0] + base[1]))
        elif kind == "A":
            line += arc(here, values[0], values[1], values[2], values[3], values[4], (values[5] + base[0], values[6] + base[1]))
        else:
            if kind in "ST":
                mirrored = last in ("CS" if kind == "S" else "QT")
                pairs.insert(0, (2 * here[0] - control[0], 2 * here[1] - control[1]) if mirrored and last else here)
            if kind == "L":
                line.append(pairs[0])
            else:
                control = pairs[-2]
                line += curve([here, *pairs])
        here, last = line[-1], kind
    if len(line) > 1:
        lines.append(line)
    return lines


def icon_lines(path):
    lines = []
    for part in ElementTree.parse(path).getroot().iter():
        kind = part.tag.split("}")[-1]
        value = {name: float(text) for name, text in part.attrib.items() if NUMBER.fullmatch(text)}
        if kind == "path":
            lines += path_lines(part.attrib["d"])
        elif kind == "circle":
            x, y, r = value["cx"], value["cy"], value["r"]
            lines += path_lines("M%f %fa%f %f 0 1 1 %f 0a%f %f 0 1 1 %f 0" % (x - r, y, r, r, 2 * r, r, r, -2 * r))
        elif kind == "rect":
            x, y, w, h = value.get("x", 0), value.get("y", 0), value["width"], value["height"]
            r = value.get("rx", value.get("ry", 0))
            corner = "a%f %f 0 0 1 " % (r, r)
            lines += path_lines("M%f %fh%f%s%f %fv%f%s%f %fh%f%s%f %fv%f%s%f %fz" % (
                x + r, y, w - 2 * r, corner, r, r, h - 2 * r, corner, -r, r, 2 * r - w, corner, -r, -r, 2 * r - h, corner, r, -r))
        elif kind == "line":
            lines.append([(value["x1"], value["y1"]), (value["x2"], value["y2"])])
        elif kind in ("polyline", "polygon"):
            numbers = [float(text) for text in NUMBER.findall(part.attrib["points"])]
            points = list(zip(numbers[::2], numbers[1::2]))
            lines.append(points + points[:1] if kind == "polygon" else points)
        elif kind not in ("svg", "title", "desc"):
            raise SystemExit("%s: <%s> is not understood" % (path, kind))
    return lines


def rows(values, width=24):
    return "".join("    %s,\n" % ",".join(map(str, values[i:i + width])) for i in range(0, len(values), width))


def main(source, header):
    fonts = sorted((ROOT / "assets/fonts").glob("*.ttf"))
    icons = sorted((ROOT / "assets/icons").glob("*.svg"))
    names = [icon.stem.upper().replace("-", "_") for icon in icons]
    Path(header).write_text(
        "/* Written by tools/ui_assets.py. */\n#ifndef GPM2X_UI_ASSETS_H\n#define GPM2X_UI_ASSETS_H\n\n"
        "enum ui_icon {\n    ICON_NONE,\n%s    ICON_COUNT\n};\n\n"
        "struct ui_font_file {\n    const char *name;\n    const unsigned char *bytes;\n    int size;\n};\n"
        "extern const struct ui_font_file ui_font_files[%d];\n#define UI_FONT_FILES %d\n\n"
        "/* Lines of an icon: the number of points, then x and y of each in hundredths; 0 ends the icon. */\n"
        "extern const short *const ui_icon_lines[ICON_COUNT];\n\n#endif\n"
        % ("".join("    ICON_%s,\n" % name for name in names), len(fonts), len(fonts)))
    with open(source, "w") as file:
        file.write('/* Written by tools/ui_assets.py. */\n#include "%s"\n\n' % Path(header).name)
        for number, font in enumerate(fonts):
            file.write("static const unsigned char font_%d[] = {\n%s};\n" % (number, rows(list(font.read_bytes()))))
        file.write("const struct ui_font_file ui_font_files[%d] = {\n" % len(fonts))
        for number, font in enumerate(fonts):
            file.write('    {"%s", font_%d, sizeof(font_%d)},\n' % (font.stem, number, number))
        file.write("};\n\nstatic const short nothing[] = {0};\n")
        for icon, name in zip(icons, names):
            values = []
            for line in icon_lines(icon):
                values.append(len(line))
                values += [round(place * UNIT) for point in line for place in point]
            file.write("static const short lines_%s[] = {\n%s};\n" % (name.lower(), rows(values + [0])))
        file.write("const short *const ui_icon_lines[ICON_COUNT] = {\n    nothing,\n%s};\n"
                   % "".join("    lines_%s,\n" % name.lower() for name in names))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
