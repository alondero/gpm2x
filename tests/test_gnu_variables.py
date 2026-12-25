import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import gnu_variables


class GnuVariables(unittest.TestCase):
    def test_keeps_every_variable_and_every_byte(self):
        masm = (ROOT / "src/game/variables.asm").read_text(encoding="latin-1")
        gnu = gnu_variables.convert(masm)
        self.assertEqual(re.findall(r"^(\w+) LABEL BYTE", masm, re.M), re.findall(r"^(\w+):", gnu, re.M))
        self.assertEqual(re.findall(r"DB (\d+) DUP", masm), re.findall(r"\.skip (\d+)", gnu))

    def test_stops_at_a_line_it_does_not_know(self):
        with self.assertRaises(SystemExit):
            gnu_variables.convert("_name DD 5")


if __name__ == "__main__":
    unittest.main()
