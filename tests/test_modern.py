"""src/modern/ promises to work without Windows and with 64 bits. Where there is a compiler for the computer itself, build it
for that and let the compiler's checks look for wrong memory use."""
import os
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MODERN = ROOT / "src/modern"
# Headers of Windows define these words, so no name in src/modern/ may be one of them.
WINDOWS_WORDS = ["-Dsmall=char", "-Dhyper=__int64", "-Dnear=", "-Dfar=", "-Dinterface=struct"]
OPTIONS = ["-std=c99", "-O1", "-g", "-Wall", "-Wextra", "-Werror", "-D_POSIX_C_SOURCE=200809L"]
CHECKS = ["-fsanitize=address,undefined", "-fno-sanitize-recover=undefined"]


def compiler_with_checks(folder):
    """The first compiler here that can build and run a program with the checks, or None."""
    source = Path(folder, "empty.c")
    source.write_text("int main(void) { return 0; }\n")
    for name in ("gcc", "clang", "cc"):
        program = Path(folder, "empty")
        if shutil.which(name) and subprocess.run([name, *CHECKS, str(source), "-o", str(program)],
                                                 capture_output=True).returncode == 0 \
                and subprocess.run([str(program)], capture_output=True).returncode == 0:
            return name
    return None


class Modern(unittest.TestCase):
    def test_no_header_of_windows_or_of_the_game(self):
        allowed = {"windows.h", "io.h", "unistd.h"}  # in save.c, for files
        for path in MODERN.glob("*.[ch]"):
            for line in path.read_text().splitlines():
                if line.startswith("#include") and path.name != "save.c":
                    with self.subTest(path.name, line=line):
                        self.assertNotIn("..", line)
                        self.assertNotIn(line.split()[1].strip('<>"'), allowed)

    @unittest.skipIf(os.name == "nt", "CMake builds modern_test on Windows")
    def test_native_build_with_checks(self):
        with tempfile.TemporaryDirectory() as folder:
            compiler = compiler_with_checks(folder)
            if compiler is None:
                self.skipTest("no compiler with the address sanitizer")
            program = Path(folder, "modern_test")
            sources = [str(path) for path in sorted(MODERN.glob("*.c"))] + [str(ROOT / "tests/modern_test.c")]
            built = subprocess.run([compiler, *OPTIONS, *WINDOWS_WORDS, *CHECKS, *sources, "-o", str(program)], capture_output=True, text=True)
            self.assertEqual(built.returncode, 0, built.stderr)
            done = subprocess.run([str(program)], cwd=folder, capture_output=True, text=True, timeout=50)
            self.assertEqual(done.returncode, 0, "\n".join(
                [line for line in done.stdout.splitlines() if line.startswith("FAILED")] + [done.stderr[-3000:]]))


if __name__ == "__main__":
    unittest.main()
