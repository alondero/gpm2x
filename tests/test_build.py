"""What tools/build.py promises about the programs it starts."""
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import build  # noqa: E402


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


if __name__ == "__main__":
    unittest.main()
