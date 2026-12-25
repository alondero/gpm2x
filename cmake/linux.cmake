# Builds the Windows program on Linux with Clang, the MinGW headers and libraries of Windows, and Wine for the tests.
# tools/build.py chooses this file; docs/CLOUD.md says what this build is good for.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)
set(CMAKE_C_COMPILER clang)
set(CMAKE_ASM_COMPILER clang)
set(CMAKE_C_COMPILER_TARGET i686-w64-mingw32)
set(CMAKE_ASM_COMPILER_TARGET i686-w64-mingw32)
set(CMAKE_RC_COMPILER llvm-rc)
set(CMAKE_EXE_LINKER_FLAGS_INIT "-fuse-ld=lld")
# Wine 9.0 of Ubuntu 24.04 crashes at its start when TMPDIR is set, as it is in a cloud session.
set(CMAKE_CROSSCOMPILING_EMULATOR env -u TMPDIR wine)
set(CMAKE_FIND_ROOT_PATH /usr/i686-w64-mingw32)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
