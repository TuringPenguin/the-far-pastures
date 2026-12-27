#!/bin/sh
set -e

cd "$(dirname "$0")"
cmake -S . -B build -DBUILD_GAME=ON
cmake --build build --target the_far_pastures
exec ./build/the_far_pastures "$@"
