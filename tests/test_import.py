"""What the port promises about the files it takes from gpm2-decomp."""
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import import_decomp  # noqa: E402

GAME = ROOT / "src/game"
PORT = ROOT / "src/port/functions"
DECOMP = ROOT.parent / "gpm2-decomp"


class Import(unittest.TestCase):
    def test_every_function_is_there(self):
        self.assertEqual(len(list((GAME / "functions").glob("*.c"))), 2277)

    def test_a_replacement_names_what_it_replaces_and_says_why(self):
        for path in PORT.glob("*.c"):
            with self.subTest(path.name):
                self.assertTrue((GAME / "functions" / path.name).is_file())
                head = path.read_text(encoding="latin-1").split("*/")[0]
                self.assertIn("Replaces src/game/functions/%s." % path.name, head)
                self.assertIn("Changed: ", head)

    def test_the_variables_keep_their_distance(self):
        """The game reads and writes past the end of some variables, so what lies behind them has to stay there."""
        text = (GAME / "variables.asm").read_text(encoding="latin-1").split("; src/platform/main.c")[0]
        place, places = 0, {}
        for line in text.splitlines():
            label, space = re.match(r"_(\w+) LABEL BYTE", line), re.match(r"\s+DB (\d+) DUP", line)
            if label:
                places[label[1]] = place
            elif space:
                place += int(space[1])
        # Virtual addresses in the original.
        self.assertEqual(places["chassis"] - places["teams"], 0x006B4780 - 0x0069EB30)
        self.assertEqual(places["DAT_0069cefc"] - places["DAT_0069ced4"], 0x28)

    def test_a_function_of_windows_gets_its_plain_name(self):
        text = import_decomp.callbacks(["int __stdcall box(int a, int b)\n{\n}\n", "void __fastcall idle(int a)\n{\n}\n"])
        self.assertIn('"/alternatename:_box=_box@8"', text)
        self.assertIn('"/alternatename:_idle=@idle@4"', text)

    def test_an_import_names_the_changed_functions_that_have_a_replacement(self):
        changed = ["functions/newest_part.c", "functions/add_control.c", "include/team.h"]
        self.assertEqual(import_decomp.replaced(changed), ["newest_part.c"])

    @unittest.skipUnless((DECOMP / ".git").exists(), "needs gpm2-decomp beside this repository")
    def test_the_imported_files_are_those_of_the_commit(self):
        done = subprocess.run([sys.executable, str(ROOT / "tools/import_decomp.py"), str(DECOMP), "--check"],
                              capture_output=True, text=True)
        self.assertEqual(done.returncode, 0, done.stdout + done.stderr)


if __name__ == "__main__":
    unittest.main()
