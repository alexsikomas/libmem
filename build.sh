#!/bin/sh
set -e
mkdir -p build

g++ -std=c++20 -Wall -Wextra -Iinclude -o build/app src/main.cpp src/lib/*.cpp

(cd build && g++ -std=c++20 -I../include -c ../src/lib/*.cpp && ar rcs libmem.a *.o && rm *.o)
