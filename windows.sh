#!/bin/sh
set -eu
mkdir -p build
compile() {
  .tools/ziglang/zig cc -target x86_64-windows-gnu -O2 -fno-exceptions -fno-rtti -Wl,--subsystem,windows src/windows.cpp src/geometry.cpp -lgdi32 -luser32 "$@"
}
compile -o build/Raster.exe
compile -DFIT_POINTS -o build/Fit.exe
