#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
"${ZIG:-zig}" c++ -target wasm32-freestanding -O3 -std=c++17 -fno-exceptions -fno-rtti -c -ISource/GoGoNinjaBlast Web/Bridge.cpp -o Web/blast.o
"${ZIG:-zig}" wasm-ld --no-entry --export=__wasm_call_ctors --export=commands --export=tick --export=mode --export=audioFlags --export=expand --allow-undefined Web/blast.o -o Web/blast.wasm
python3 Web/pack.py
