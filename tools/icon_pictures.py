"""Write src/platform/icon_pictures.c: which icon of gpm2x stands for which picture of the original.

    python tools/icon_pictures.py ../gpm2x-assets          write the table
    python tools/icon_pictures.py ../gpm2x-assets --check  compare it with the file, change nothing

The table knows a picture of the original by a hash, so nothing of the picture itself is in this repository, and a picture
that a mod or another language changed is not found: the game then shows that picture as it always did.
"""
import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TARGET = ROOT / "src/platform/icon_pictures.c"
OK, PREVIOUS, NEXT, ADVICE = ("FLAG", "OK"), ("PREVIOUS", "Previous"), ("NEXT", "Next"), ("ADVICE", "Advice")
CANCEL, REPAIR, GRAPH, ACQUIRE = ("CANCEL", "Cancel"), ("WRENCH", "Repair"), ("GRAPH", "Graph"), ("BINOCULARS", "Acquire")
CAR = [("ENGINE", "Internal"), ("CAR_PLAN", "External"), ("LAPTOP", "Driver Aids"), ("HEADPHONES", "Orders"),
       ("RETIRED_CAR", "Retired"), ("CAR_SETUP", "Car setup")]
TOOLS = """INTERNALS EXTERNALS DRIVER_AIDS CAR_SETUP DRIVER_SETUP FACILITIES MANUFACTURING DESIGNER ENGINEER MECHANIC MANAGER
    DRIVERS INJURED DRIVERS_TITLE TEAMS_TITLE YEARLY HISTORY LAST_RACE PAST_WINNERS RESEARCH CHASSIS ACQUIRE SPONSORS_TIME
    SPONSOR_CONTRACTS SPONSOR_DEALS MERCHANDISE NEWS TESTING BANK PROFIT INSURANCE RACE PERSONNEL RULES DIARY EMAIL ENGINE
    TYRES SPARES FUEL SECURITY BACK""".split()

# Sheets with a pressed and a normal picture of each button, in this order. None leaves the picture of the original.
BUTTONS = {
    "GENLARGE": [("CROSS", ""), ("TICK", ""), OK, ("LIGHTS", "OK"), CANCEL, None, PREVIOUS, NEXT, ("TRASH", "Delete"),
                 ("LENS", "Look")],
    "GENERAL": [OK, PREVIOUS, NEXT, ("CANCEL", "Delete"), ACQUIRE, ("GIFT", "Acquire"), ("COINS", ""), ("PHONE", "Contact")],
    "MAINBUTT": [("CHASSIS", "Design"), ("PERSONNEL", "Personnel"), ("TROPHY", "Results"), ("WRENCH", "R&D"),
                 ("PUZZLE", "Sponsors"), ("CAMERA", "News"), ("STOPWATCH", "Test"), ("COINS", "Finance"),
                 ("RACE_CAR", "Race")],
    "MBEX": [("SWAP", "Next Team"), ("COMPUTER", "Your Desk"), ("CONTRACT", "Contracts")],
    "ENGINE": [("LENS", "Look"), ("COINS", "Offer-Deal")],
    "EXTEXT": [OK],
    "TESTBUTT": [None, ("OMEGA", "End Test"), ("REPORT", "Test Report"), *CAR, ("ALPHA", "Start Test")],
    "ABORT": [None, CANCEL, ("CROSS", "Abort")],
    "CHASBUTT": [None, ("PUZZLE", "Buy Parts")],
    "CARSET": [None, ("LOAD", "Load"), ("SAVE", "Save"), ("PLANS", "Copy plans"), ("STOPWATCH", "Test"), ADVICE, ACQUIRE],
    "WINDTUNN": [("WIND", "Wind Tunnel")],
    "PROFIT": [None, ("YEAR", "Year"), ("CAR_SIDE", "Last Race")],
    "OKADVICE": [OK, ADVICE],
    "CALLCANC": [None, ("PHONE", "Slave"), ("PHONE_MASTER", "Master")],
    "PITBUTTS": [OK, CANCEL, REPAIR, *CAR],
    "PERSBUTT": [("HELMET", "Rookie"), ("CONTRACT_TORN", "Drop Driver"), OK, ("COINS", "Offer-Deal")],
    "PTSPOS": [("ONE", "Position"), ("TEN", "Points")],
    "NEWPARTS": [("NEW_PARTS", "New Parts")],
    "CFGHOTS": [None, None, ("CLEAR_ALL", "Clear all")],
    "RECORDS": [("RECORDS", "Records")],
    "RETIRE": [("RETIRED_CAR", "Retired")],
    "PHASEBUT": [None, ("SAVE", "Save")],
    "STUDBUTT": [None, ("CAR_PLAN", "End Race")],
    "ACHIEVE": [None, PREVIOUS, NEXT, GRAPH],
    "SCRUITS": [None, ("SCALES", "Appeal")],
    "CFGMAIN": [("LAYOUT_RIGHT", ""), ("LAYOUT_TOP", ""), ("LAYOUT_CORNER", ""), ("LAYOUT_BLOCK", ""),
                ("LAYOUT_SPREAD", ""), ("PICTURE", "")],
    "FACILITY": [OK, ADVICE, ("BRICKS", "Construct"), ("SELL", "Sell")],
    "WINDBUTT": [("FAN_TURNING", "Start"), ("FAN", "Stop")],
    "SPONBUTT": [None, GRAPH, None, ("CONTRACT", "Contracts"), ("MUG", "Merchandise"), ADVICE, NEXT, PREVIOUS],
    "LETTBUTT": [REPAIR],
}
RACE = ["WRENCH_DIAGONAL", "MOBILE", "FORWARD", "SWAP", "FLAG", "CARS_NEAR", "KMH", "TROPHY", "FOCUS_CAR", "TV_CAMERA", None,
        "CAR_SIDE", "CROSS", "ZOOM", "STOPWATCH_HAND", "TIMES_SCREEN", "GRAPH", "LIGHTNING", "LIGHTS", None, None, "SCREEN",
        "PIT_BOXES", "HELICOPTER", "TIMES_CARS", "SUN", "CLOUDS", "RAIN_1", "RAIN_2", "RAIN_3"]


# Symbols that are part of the picture of a page: icon, x, y, width, height, and where the page beside it is clean: so many
# pixels to the right, or (if that is 0) so many rows above and below. Without an icon, the place is only cleaned.
PLACES = {"TRACKS/TRAKBASE.PCX": [
    ("TRACK", 176, 405, 27, 24, 27, 0), ("FUEL", 235, 406, 26, 22, 27, 0), ("TYRE", 295, 406, 25, 22, 26, 0),
    *[("ARROW", x, 437, 55, 13, 0, 5) for x in (178, 238, 298)], ("ARROW", 582, 409, 55, 13, 0, 5),
    ("1", 407, 407, 13, 16, 0, 4), ("2", 446, 407, 17, 16, 0, 4), ("3", 485, 407, 17, 16, 0, 4), ("4", 524, 407, 18, 16, 0, 4)]}
PLACES["TVSTUDIO.PCX"] = [(icon, x + right, y, width, height, aside, rows) for right in (0, 197) for
                          icon, x, y, width, height, aside, rows in (
    (None, 246, 302, 1, 22, 0, 1), (None, 307, 302, 1, 22, 0, 1), (None, 367, 302, 1, 22, 0, 1), # lines that a symbol touches
    ("TRACK", 247, 302, 25, 22, 27, 0), ("FUEL", 308, 302, 24, 22, 26, 0), ("TYRE", 368, 302, 23, 22, 26, 0),
    ("ARROW", 250, 332, 55, 13, 0, 5), ("ARROW", 311, 332, 55, 13, 0, 5), ("ARROW", 371 + (right > 0), 332, 55, 13, 0, 5),
    ("1", 274, 355, 13, 15, 13, 0), ("2", 311, 355, 17, 15, 17, 0), ("3", 351, 355, 17, 15, 17, 0),
    ("4", 386, 355, 18, 15, 18, 0))]


def page(file):
    """The pixels of a PCX file of 640 x 460."""
    data, pixels, at = file.read_bytes(), bytearray(), 128
    while len(pixels) < 640 * 460:
        count = 1
        if data[at] >= 0xC0:
            count, at = data[at] - 0xC0, at + 1
        pixels += data[at:at + 1] * count
        at += 1
    return pixels


def places(folder):
    lines = []
    for name, symbols in PLACES.items():
        pixels = page(folder / name)
        for icon, x, y, width, height, aside, rows in symbols:
            inside = b"".join(pixels[row * 640 + x:row * 640 + x + width] for row in range(y, y + height))
            lines.append("    {0x%08xu, %d, %d, %d, %d, %s, %d, %d}, /* %s */" % (
                picture_hash(inside), x, y, width, height, "ICON_STRIP_" + icon if icon else "ICON_COUNT", aside, rows, name.split("/")[-1].split(".")[0]))
    return lines


def pictures(folder):
    """(sheet, number, pixels, width, height, icon, plate, pressed, label) for every picture that has an icon."""
    def sheet(name, width, height):
        data = (folder / (name + ".EDY")).read_bytes()
        return [data[at:at + width * height] for at in range(0, len(data) - width * height + 1, width * height)]

    def pairs(name, width, height, icons, plate, pressed_first=True):
        found = sheet(name, width, height)
        for number, icon in enumerate(icons):
            for side in (0, 1):
                if icon and number * 2 + side < len(found):
                    word, label = icon if isinstance(icon, tuple) else (icon, "")
                    yield (name, number * 2 + side, found[number * 2 + side], width, height, word, plate,
                           int(pressed_first and side == 0), label)

    for name, icons in BUTTONS.items():
        yield from pairs(name, 60, 44, icons, "BUTTON")
    yield from pairs("RACE_30", 30, 28, RACE, "BUTTON")
    tools = ["TOOL_" + name for name in TOOLS] + ["TOOL_ADVICE", "TOOL_STOPWATCH", "RED_CROSS", "RED_TICK"]
    yield from pairs("HOTBUTTS", 20, 20, tools, "TOOL")
    yield from pairs("HEXHOTS", 16, 16, tools[:len(TOOLS)], "MENU", pressed_first=False)
    yield "SLIDEBAR", 0, sheet("SLIDEBAR", 5, 21)[0], 5, 21, "SLIDER", "NONE", 0, ""
    for number, name in enumerate(("SUN", "CLOUD", "OVERCAST", "RAIN", "STORM")):
        yield "RACEBUTT", 78 + number, sheet("RACEBUTT", 20, 20)[78 + number], 20, 20, "WEATHER_" + name, "SKY", 0, ""
    for number, name in enumerate(("RED_CROSS", "RED_TICK", "BLACK_FLAG", "GREEN_FLAG")):
        yield "MINI_STD", number, sheet("MINI_STD", 20, 20)[number], 20, 20, name, "NONE", 0, ""
    for number, name in enumerate(("RED_CROSS", "RED_TICK", "BLACK_FLAG")):
        yield "TICKCROS", number, sheet("TICKCROS", 40, 36)[number], 40, 36, name, "NONE", 0, ""


def picture_hash(pixels):
    """The same as icon_hash() in src/platform/icons.c."""
    value = 2166136261
    for pixel in pixels:
        value = (value ^ pixel) * 16777619 & 0xFFFFFFFF
    return value


def table(folder):
    rows = {}
    for name, number, pixels, width, height, icon, plate, pressed, label in pictures(folder):
        if len(set(pixels)) < 2:
            continue  # an empty place in the sheet
        key = picture_hash(pixels), width * height
        row = (icon, plate, pressed, label)
        if key in rows and rows[key][0] != row:
            raise SystemExit("%s %d is also %s: %s and %s" % (name, number, rows[key][1], row, rows[key][0]))
        rows.setdefault(key, (row, "%s %d" % (name, number)))
    lines = ["/* Written by tools/icon_pictures.py from the player's files. Do not edit; change the tool. */",
             '#include <stddef.h>', "", '#include "icons.h"', "", "/* In the order of the hashes. */",
             "static const struct icon_picture pictures[] = {"]
    lines += ['    {0x%08xu, %d, ICON_%s, ICON_PLATE_%s, %d, "%s"}, /* %s */' % (*key, *row, place)
              for key, (row, place) in sorted(rows.items())]
    return "\n".join(lines) + """
};

const struct icon_picture *icon_find(const unsigned char *pixels, int width, int height)
{
    int size = width * height, low = 0, high = sizeof(pictures) / sizeof(pictures[0]) - 1;
    unsigned hash;

    if (!((width == 60 && height == 44) || (width == 30 && height == 28) || (width == 20 && height == 20)
          || (width == 16 && height == 16) || (width == 5 && height == 21) || (width == 40 && height == 36))) {
        return NULL;
    }
    hash = icon_hash(pixels, size);
    while (low <= high) {
        int middle = (low + high) / 2;
        if (pictures[middle].hash == hash) {
            return pictures[middle].size == size ? &pictures[middle] : NULL;
        }
        if (pictures[middle].hash < hash) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return NULL;
}

static const struct icon_place places[] = {
""" + "\n".join(places(folder)) + """
};

const struct icon_place *icon_places(int *count)
{
    *count = sizeof(places) / sizeof(places[0]);
    return places;
}
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("folder", type=Path, help="folder with the files of the game (English version 1.02b)")
    parser.add_argument("--check", action="store_true")
    options = parser.parse_args()
    text = table(options.folder)
    if options.check:
        if TARGET.read_text() != text:
            sys.exit("%s is not what this tool writes" % TARGET)
        return
    TARGET.write_text(text, newline="\n")
    print(text.count("ICON_PLATE_"), "pictures")


if __name__ == "__main__":
    main()
