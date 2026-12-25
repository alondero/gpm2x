#!/bin/bash
# Setup script of the Claude Code cloud environment for gpm2x (docs/CLOUD.md). Runs as root on Ubuntu 24.04. It
# uses nothing from the repository: paste it into the environment's "Setup script" box.
set -e
export DEBIAN_FRONTEND=noninteractive
dpkg --add-architecture i386
apt-get update -q || true # an unreachable extra source is no reason to stop; a missing package below is
# clang, lld, llvm: compiler, linker and assembler. mingw-w64: headers and libraries of Windows. wine32: runs the tests.
apt-get install -y -q --no-install-recommends \
    clang lld llvm cmake ninja-build python3 git \
    gcc-mingw-w64-i686-win32 mingw-w64-i686-dev wine wine32:i386 xvfb xauth
# The first start of Wine takes a while; do it here, where the result is kept.
WINEDEBUG=-all WINEDLLOVERRIDES="mscoree,mshtml=" timeout 100 xvfb-run -a wine wineboot --init || true
WINEDEBUG=-all timeout 30 wineserver -w || true
echo "gpm2x: the cloud environment is ready"
