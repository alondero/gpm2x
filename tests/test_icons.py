"""The icons need neither Windows nor the game: draw them all with the checks of the computer's own compiler. With the
player's files, compare the table of pictures with them."""
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from test_modern import CHECKS, OPTIONS, compiler_with_checks

ROOT = Path(__file__).resolve().parents[1]
FILES = Path(os.environ.get("GPM2_ASSETS", ROOT.parent / "gpm2x-assets"))


class Icons(unittest.TestCase):
    @unittest.skipIf(os.name == "nt", "CMake builds icons_test on Windows")
    def test_native_build_with_checks(self):
        with tempfile.TemporaryDirectory() as folder:
            compiler = compiler_with_checks(folder)
            if compiler is None:
                self.skipTest("no compiler with the address sanitizer")
            program = Path(folder, "icons_test")
            sources = [str(ROOT / name) for name in ("tests/icons_test.c", "src/platform/icons.c", "src/platform/icon_pictures.c")]
            built = subprocess.run([compiler, *OPTIONS, *CHECKS, "-I", str(ROOT / "src/platform"), *sources, "-lm", "-o",
                                    str(program)], capture_output=True, text=True)
            self.assertEqual(built.returncode, 0, built.stderr)
            done = subprocess.run([str(program)], capture_output=True, text=True, timeout=50)
            self.assertEqual(done.returncode, 0, done.stdout + done.stderr[-3000:])

    @unittest.skipUnless((FILES / "GENERAL.EDY").exists(), "needs the files of the game")
    def test_table_of_pictures(self):
        done = subprocess.run([sys.executable, str(ROOT / "tools/icon_pictures.py"), str(FILES), "--check"],
                              capture_output=True, text=True)
        self.assertEqual(done.returncode, 0, done.stderr)


if __name__ == "__main__":
    unittest.main()
