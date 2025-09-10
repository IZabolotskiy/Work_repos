#!/bin/bash
mkdir -p build
cd build
#BULLET_ROOT=
cmake DCMAKE_INSTALL_PREFIX=/usr/local/include/ -S ../ -B .
make && make Shaders && ./LveEngine
cd ..
