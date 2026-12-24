#!/bin/sh
set -e

cd "$(dirname "$0")"
cmake -S . -B build
cmake --build build
exec ./build/the_far_pastures "$@"
