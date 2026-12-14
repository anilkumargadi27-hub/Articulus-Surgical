#!/bin/sh
set -eu
mkdir -p build
.tools/ziglang/zig cc -target wasm32-freestanding -O3 -nostdlib -Wl,--no-entry -rdynamic -fvisibility=default -s src/geometry.cpp -o build/geometry.wasm
cp build/geometry.wasm site/
