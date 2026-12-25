"""Write src/game/variables.asm in the form that Clang assembles: python tools/gnu_variables.py INPUT OUTPUT."""
import re
import sys
from pathlib import Path

FORMS = [(r"\s*(;.*)?", ""), (r"\.386|\.model flat|OPTION CASEMAP:NONE|END|\w+ ENDS", ""),
         (r"\w+ SEGMENT PARA PUBLIC 'BSS'", ".bss\n.balign 16"), (r"ALIGN (\d+)", r".balign \1"),
         (r"PUBLIC (\w+)", r".globl \1"), (r"(\w+) LABEL BYTE", r"\1:"), (r"\s+DB (\d+) DUP \(\?\)", r"    .skip \1")]


def convert(text):
    output = []
    for number, line in enumerate(text.splitlines(), 1):
        for pattern, form in FORMS:
            found = re.fullmatch(pattern, line)
            if found:
                output += [found.expand(form)] if form else []
                break
        else:
            raise SystemExit("line %d has a form that tools/gnu_variables.py does not know: %s" % (number, line))
    return "\n".join(output) + "\n"


if __name__ == "__main__":
    Path(sys.argv[2]).write_text(convert(Path(sys.argv[1]).read_text(encoding="latin-1")), encoding="latin-1", newline="\n")
