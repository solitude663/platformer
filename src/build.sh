#!/usr/bin/bash

include_flags="$(pkg-config --cflags sdl3) -I../external/include -I/home/tonii/projects/core/src/core/"
lib_flags="$(pkg-config --libs sdl3)"

g++ $include_flags -o ../build/platformer ./main.cpp ./glad.c $lib_flags

# ../build/platformer
