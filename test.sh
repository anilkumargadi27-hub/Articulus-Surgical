#!/bin/sh
set -eu
mkdir -p build
g++ -std=c++11 -Wall -Wextra -Werror -pedantic src/geometry.cpp tests/geometry.cpp -o build/check
./build/check
