#!/bin/sh
set -e
mkdir -p build

(cd build && g++ -std=c++20 -Wall -Wextra -I../include -c ../src/*.cpp && ar rcs libmem.a *.o && rm *.o)
