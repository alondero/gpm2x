"""Configure and build gpm2x from any prompt: with Visual C++ for 32-bit programs, or on Linux with Clang and Wine.

    python tools/build.py            build
    python tools/build.py --test     build, then run the tests
"""
import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
VSWHERE = Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / "Microsoft Visual Studio/Installer/vswhere.exe"


def windows_kit():
    """The newest Windows kit that has the 32-bit libraries. An uninstalled kit can leave some of its folders behind."""
    libraries = VSWHERE.parents[2] / "Windows Kits/10/Lib"
    needed = ("ucrt/x86/ucrtd.lib", "um/x86/user32.lib")
    complete = [folder.name for folder in libraries.glob("10.*") if all((folder / name).is_file() for name in needed)]
    if not complete:
        raise SystemExit("no Windows 10 or 11 SDK with 32-bit libraries found under %s" % libraries)
    return max(complete, key=lambda name: [int(part) for part in name.split(".")])


def environment():
    """The environment of an x86 compiler prompt."""
    if os.environ.get("VSCMD_ARG_TGT_ARCH") == "x86":
        return dict(os.environ)
    found = subprocess.run([str(VSWHERE), "-latest", "-products", "*", "-requires",
                            "Microsoft.VisualStudio.Component.VC.Tools.x86.x64", "-property", "installationPath"],
                           capture_output=True, text=True, check=True).stdout.strip()
    if not found:
        raise SystemExit("no Visual C++ found; install the Visual Studio build tools")
    script = Path(found) / "VC/Auxiliary/Build/vcvarsall.bat"
    lines = subprocess.run('"%s" x86 %s >nul && set' % (script, windows_kit()), shell=True, capture_output=True, text=True, check=True).stdout
    return dict(line.split("=", 1) for line in lines.splitlines() if "=" in line)


def native_program(name, variables):
    """The first program of this name on the PATH that is made for Windows itself. MSYS2, devkitPro and Cygwin bring a
    CMake that writes Unix paths and cannot drive Ninja; their folders have the DLL that emulates Unix."""
    path = next((value for key, value in variables.items() if key.upper() == "PATH"), "")
    for folder in path.split(os.pathsep):
        if folder and not any(Path(folder, dll).is_file() for dll in ("msys-2.0.dll", "cygwin1.dll")):
            found = shutil.which(name, path=folder)
            if found and Path(found).parent == Path(folder):
                return found
    raise SystemExit("no %s for Windows found on the PATH; install it from cmake.org" % name)


def missing_tools(tests):
    """The programs that the build on Linux needs and this computer does not have."""
    # The import library stands for the MinGW package, which has no program that the build calls.
    needed = ["clang", "lld", "llvm-rc", "cmake", "ninja"] + (["wine", "xvfb-run"] if tests else [])
    return [name for name in needed if not shutil.which(name)] + (
        [] if Path("/usr/i686-w64-mingw32/lib/libuser32.a").is_file() else ["mingw-w64"])


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--test", action="store_true", help="run the tests after the build")
    arguments = parser.parse_args(argv)
    windows = os.name == "nt"
    if not windows and missing_tools(arguments.test):
        raise SystemExit("missing: %s. Run: sudo bash tools/cloud/setup.sh (docs/CLOUD.md)" % ", ".join(missing_tools(arguments.test)))
    # Wine runs the tests. It needs a display, which xvfb-run provides, and is told to keep its own remarks quiet.
    variables = environment() if windows else dict(os.environ, WINEDEBUG="-all")
    cmake, ctest = (native_program(name, variables) if windows else name for name in ("cmake", "ctest"))
    steps = []
    if not (BUILD / "build.ninja").is_file():
        steps.append([cmake, "-S", str(ROOT), "-B", str(BUILD), "-G", "Ninja", "-DCMAKE_BUILD_TYPE=RelWithDebInfo",
                      *([] if windows else ["-DCMAKE_TOOLCHAIN_FILE=" + str(ROOT / "cmake/linux.cmake")])])
    steps.append([cmake, "--build", str(BUILD)])
    if arguments.test:
        steps.append([*([] if windows else ["xvfb-run", "-a"]), ctest, "--test-dir", str(BUILD), "--output-on-failure", "--parallel", "4"])
    for step in steps:
        done = subprocess.run(step, env=variables, shell=windows).returncode
        if done:
            return done
    return 0


if __name__ == "__main__":
    sys.exit(main())
