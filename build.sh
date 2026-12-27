#!/bin/sh
# Builds proper-nr-bridge. The compilers of llvm-mingw must be in PATH.
set -e
cd "$(dirname "$0")"
clang --target=x86_64-w64-mingw32 -O2 -Wall -Wextra -Werror -fno-optimize-sibling-calls -shared -s -static bridge.c -o nvngx.dll_dlssnr.dll
