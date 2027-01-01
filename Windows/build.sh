#!/bin/sh
set -eu
cd "$(dirname "$0")"
zig=${ZIG:-zig}
mkdir -p ../Binaries/Win64
out=../Binaries/Win64
"$zig" rc /fo "$out/game.res" game.rc
"$zig" c++ -target x86_64-windows-gnu -O2 -std=c++17 -fno-exceptions -fno-rtti \
    -I../Source/GoGoNinjaBlast -c Native.cpp -o "$out/game.obj"
"$zig" cc -target x86_64-windows-gnu -O2 -s -Wl,--subsystem,windows "$out/game.obj" "$out/game.res" \
    -ld3d9 -luser32 -lole32 -lwinmm -o "$out/GoGoNinjaBlast.exe"
