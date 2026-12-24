"""Bring the matched source of gpm2-decomp into src/game/.

src/game/ is a copy of one commit of the decompilation, named in DECOMP_COMMIT. Nobody edits it here: a correction is
made in gpm2-decomp, proven there, and imported again. Changes of the port live in src/port/ (see docs/ARCHITECTURE.md).

    python tools/import_decomp.py ../gpm2-decomp            the commit in DECOMP_COMMIT
    python tools/import_decomp.py ../gpm2-decomp --to HEAD  another commit, and record it
    python tools/import_decomp.py ../gpm2-decomp --check    say whether src/game/ is what the import gives
"""
import argparse
import io
import re
import subprocess
import tarfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "src" / "game"
PIN = ROOT / "DECOMP_COMMIT"
EMPTY_END = 0x00713E80  # the variables of the C runtime followed here
# Variables of the serial port library, which the port does not contain.
LEFT_OUT = {"DAT_0054dfb4", "DAT_0054dfb8"}
# Pictures that src/platform/main.c reads from the player's GPM2.EXE.
FROM_ORIGINAL = {"tag_player_picture"}
NOTICE = "/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */\n"


def git(decomp, *arguments):
    return subprocess.run(["git", "-C", str(decomp), *arguments], capture_output=True, check=True).stdout


def read_commit(decomp, commit):
    """{path: text} of the matched source in one commit."""
    archive = tarfile.open(fileobj=io.BytesIO(git(decomp, "archive", commit, "src/match", "src/data")))
    # latin-1 keeps every byte: some texts of the game hold letters of the Windows character set.
    return {item.name: archive.extractfile(item).read().decode("latin-1").replace("\r\n", "\n")
            for item in archive.getmembers() if item.isfile()}


def addresses(names):
    """{name: address} from names.tsv."""
    found = {}
    for line in names.splitlines():
        fields = line.split("\t")
        if len(fields) >= 2 and re.fullmatch(r"0x[0-9a-fA-F]{8}", fields[1]):
            found[fields[0]] = int(fields[1], 16)
    return found


def game_files(source):
    """{path under src/game/: text}. A function gets a file with its own name."""
    names = addresses(source["src/match/names.tsv"])
    by_address = {va: name for name, va in names.items()}
    result, taken = {}, {}
    for path, text in sorted(source.items()):
        folder, name = path.rsplit("/", 1)
        if folder == "src/data" and name.endswith(".c"):
            if name != "variables.c":
                result["data/" + name] = NOTICE + text.replace('"../match/', '"')
        elif folder == "src/match" and name.endswith(".h"):
            result["include/" + name] = NOTICE + text
        elif folder == "src/match" and name.endswith(".c"):
            va = re.fullmatch(r"fn_([0-9a-f]{8})\.c", name)
            stem = by_address.get(int(va[1], 16), "FUN_" + va[1]) if va else name[:-2]
            if stem.lower() in taken:  # Windows does not tell small letters from capitals
                stem += "_" + va[1]
            taken[stem.lower()] = path
            result["functions/%s.c" % stem] = NOTICE + text
    functions = [text for name, text in result.items() if name.startswith("functions/")]
    result["variables.asm"] = layout(source["src/data/variables.c"], names, functions,
                                     [text for name, text in result.items() if name.startswith("data/")])
    result["callbacks.c"] = callbacks(functions)
    return result


CONVENTION = re.compile(r"^(?!extern|typedef|__declspec)[\w \*]*\b(__stdcall|__fastcall|WINAPI|CALLBACK)\s+(\w+)\(([^;{]*)\)\s*\{", re.M)


def callbacks(functions):
    """Aliases for functions with a calling convention of their own.

    Other files pass such functions to Windows after declaring them without the convention, so they ask the linker
    for the plain name. The original build had one symbol table for both.
    """
    lines = [NOTICE.rstrip(), "/* The names under which other files refer to functions that Windows calls. */"]
    for text in functions:
        for convention, name, parameters in CONVENTION.findall(text):
            if name == "WinMain":
                continue
            count = 0 if parameters.strip() in ("", "void") else parameters.count(",") + 1
            real = ("@%s@%d" if convention == "__fastcall" else "_%s@%d") % (name, count * 4)
            for asked in ["_" + name] + (["_%s@0" % name] if count and convention != "__fastcall" else []):
                lines.append('#pragma comment(linker, "/alternatename:%s=%s")' % (asked, real))
    return "\n".join(lines) + "\n"


DEFINITION = re.compile(r"(?:struct |unsigned )?\w+ (?:\(\*)?\*?(\w+)[^;]*;")


INITIALISED = (0x00715000, 0x0071EB6C)
DATA_NAME = re.compile(r"^(?:const |static )*(?:struct \w+|(?:unsigned |signed )?\w+)\s+(?:\(\*)?\**\s*(\w+)\)?[^;=]*(?:=|;)", re.M)
# The records with a starting value whose members other files know by names of their own.
NAMED_RECORDS = ("game_settings", "currency_choice")
IDENTIFIER = re.compile(r"\b[A-Za-z_]\w*\b")


def inner_names(names, functions, data):
    """Names that no file defines on its own: {address: name} inside empty variables, and [(rows, end)] of NAMED_RECORDS."""
    used = set().union(*(IDENTIFIER.findall(text) for text in functions))
    defined = set().union(*(DATA_NAME.findall(text) for text in data))
    empty, inside = {}, {}
    for name in used:
        numbered = re.fullmatch(r"DAT_([0-9a-f]{8})", name)
        va = int(numbered[1], 16) if numbered else names.get(name)
        if va is None or name in defined:
            continue
        if 0x0053E000 <= va < EMPTY_END:
            empty[va] = name
        elif INITIALISED[0] <= va < INITIALISED[1] and name not in FROM_ORIGINAL:
            inside[va] = name
    starts = sorted(names[name] for name in defined if name in names)
    records = []
    for record in NAMED_RECORDS:
        base = names[record]
        end = next(va for va in starts if va > base)
        members = {va: inside.pop(va) for va in list(inside) if base <= va < end}
        records.append((sorted({**members, base: record}.items()), end))
    if inside:
        raise SystemExit("names inside other records than those in NAMED_RECORDS: " + ", ".join(sorted(inside.values())))
    return empty, records


def labels(rows, end):
    """Assembler lines for [(address, name)], each at its distance from the first."""
    output = []
    for (va, name), (following, _name) in zip(rows, rows[1:] + [(end, None)]):
        if not name.startswith("unused_"):
            output += ["PUBLIC _%s" % name, "_%s LABEL BYTE" % name]
        if following > va:
            output.append("    DB %d DUP (?)" % (following - va))
    return output


def layout(text, names, functions, data):
    """Assembler labels that put every variable without a starting value at its original distance from the others.

    Many of them are parts of one record, and the game reads some past their end, so their order and distance matter.
    A C compiler promises neither.
    """
    rows = []
    for line in text.splitlines():
        found = DEFINITION.match(line)
        if found and found[1] not in LEFT_OUT:
            rows.append((names.get(found[1]) or int(found[1][-8:], 16), found[1]))
    inner, records = inner_names(names, functions, data)
    there = {name for _va, name in rows}
    rows = sorted(rows + [(va, name) for va, name in inner.items() if name not in there])
    kept = []
    for members, end in records:
        name = members[0][1]
        kept += ["ALIGN 8", *labels(members, end), "PUBLIC _%s_end" % name, "_%s_end LABEL BYTE" % name]
    return "\n".join([
        "; Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md.",
        "; The variables of the game that start empty, at their original distance from each other.",
        ".386", ".model flat", "OPTION CASEMAP:NONE", "", "game_variables SEGMENT PARA PUBLIC 'BSS'", *labels(rows, EMPTY_END),
        "", "; src/platform/main.c copies the starting values of these records from src/game/data/season.c.", *kept,
        "game_variables ENDS", "", "END", ""])


def write(files):
    """Make src/game/ hold exactly these files. An unchanged file keeps its date, so that it is not compiled again."""
    for old in sorted(GAME.rglob("*"), reverse=True):
        if old.is_dir():
            if not any(old.iterdir()):
                old.rmdir()
        elif old.relative_to(GAME).as_posix() not in files:
            old.unlink()
    for name, text in files.items():
        target, content = GAME / name, text.encode("latin-1")
        if not target.is_file() or target.read_bytes().replace(b"\r\n", b"\n") != content:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(content)


def differences(files):
    """The paths under src/game/ that are not what the import gives."""
    there = {path.relative_to(GAME).as_posix(): path.read_bytes().replace(b"\r\n", b"\n")
             for path in GAME.rglob("*") if path.is_file()}
    return sorted(name for name in set(there) | set(files) if there.get(name) != files.get(name, "").encode("latin-1")
                  or name not in files)


def replaced(changed):
    """Of the changed files, the functions that the port replaces."""
    names = {name.rsplit("/", 1)[1] for name in changed if name.startswith("functions/")}
    return sorted(names & {path.name for path in (ROOT / "src/port/functions").glob("*.c")})


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("decomp", type=Path, help="a checkout of gpm2-decomp")
    parser.add_argument("--to", metavar="COMMIT", help="import this commit and record it in DECOMP_COMMIT")
    parser.add_argument("--check", action="store_true", help="compare only")
    arguments = parser.parse_args(argv)
    wanted = arguments.to or PIN.read_text(encoding="ascii").strip()
    commit = git(arguments.decomp, "rev-parse", wanted + "^{commit}").decode("ascii").strip()
    files = game_files(read_commit(arguments.decomp, commit))
    if arguments.check:
        wrong = differences(files)
        for name in wrong:
            print("not what the import gives: src/game/" + name)
        print("%d files compared with gpm2-decomp %s, %d differ" % (len(files), commit[:8], len(wrong)))
        return 1 if wrong else 0
    changed = differences(files)
    write(files)
    for name in replaced(changed):
        print("changed, and replaced by src/port/functions/%s: see whether the replacement needs the change" % name)
    PIN.write_text(commit + "\n", encoding="ascii", newline="\n")
    print("%d files imported from gpm2-decomp %s" % (len(files), commit[:8]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
