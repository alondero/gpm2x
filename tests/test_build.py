"""What tools/build.py promises about the programs it starts."""
import os
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import build  # noqa: E402


class Sources(unittest.TestCase):
    def test_only_the_game_uses_its_own_qsort(self):
        """runtime.c has the qsort of 1994. Where <stdlib.h> declares it, Visual C++ takes that of today as well and does not
        link; the linker on Linux says nothing."""
        for path in sorted((build.ROOT / "src").rglob("*.c")):
            if path.name == "runtime.c" or "game" in path.relative_to(build.ROOT / "src").parts[:1]:
                continue
            code = re.sub(r"/\*.*?\*/", "", path.read_text(encoding="latin-1"), flags=re.S)
            with self.subTest(path.name):
                self.assertNotRegex(code, r"\bqsort\s*\(")


@unittest.skipUnless(os.name == "nt", "the build on Windows")
class Build(unittest.TestCase):
    def test_a_unix_style_cmake_earlier_on_the_path_is_passed_over(self):
        """devkitPro and MSYS2 put a CMake on the PATH that cannot drive Ninja on Windows."""
        with tempfile.TemporaryDirectory() as folder:
            unix, native = Path(folder, "msys/usr/bin"), Path(folder, "native")
            for path in (unix / "msys-2.0.dll", unix / "cmake.exe", unix / "ctest.exe",
                         native / "cmake.exe", native / "ctest.exe"):
                path.parent.mkdir(parents=True, exist_ok=True)
                path.touch()
            environment = {"Path": os.pathsep.join([str(unix), str(native)])}
            done = subprocess.CompletedProcess([], 0)
            with mock.patch.object(build, "environment", return_value=environment), \
                    mock.patch.object(build, "BUILD", Path(folder, "build")), \
                    mock.patch.object(build.subprocess, "run", return_value=done) as run:
                build.main(["--test"])
            started = [os.path.normcase(call.args[0][0]) for call in run.call_args_list]
            expected = [native / "cmake.exe", native / "cmake.exe", native / "ctest.exe"]
            self.assertEqual(started, [os.path.normcase(str(path)) for path in expected])


@unittest.skipIf(os.name != "nt" and build.missing_tools(False), "needs the tools of the build")
class Options(unittest.TestCase):
    def test_options_left_in_an_old_build_folder_are_not_used(self):
        """An /O2 in the cache of an older build stood before the /Od of the game: a warning for each of 2,300 files."""
        windows = os.name == "nt"
        variables = build.environment() if windows else dict(os.environ)
        cmake = build.native_program("cmake", variables) if windows else "cmake"
        for kind in ("RelWithDebInfo", "Release", "MinSizeRel"):
            with self.subTest(kind), tempfile.TemporaryDirectory() as folder:
                subprocess.run([cmake, "-S", str(build.ROOT), "-B", folder, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=" + kind,
                                "-DCMAKE_C_FLAGS_%s=-DLEFT_FROM_AN_OLD_BUILD" % kind.upper(),
                                *([] if windows else ["-DCMAKE_TOOLCHAIN_FILE=" + str(build.ROOT / "cmake/linux.cmake")])],
                               env=variables, check=True, capture_output=True)
                self.assertNotIn("LEFT_FROM_AN_OLD_BUILD", Path(folder, "build.ninja").read_text(errors="replace"))


if __name__ == "__main__":
    unittest.main()
