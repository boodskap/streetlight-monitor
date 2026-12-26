#!/bin/sh
# Checks that need no hardware. Needs g++.
# The radio messages and the payload formatter are tested in the receiver's repository.
set -e
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
# The sketch itself, with stand-ins for the board and for sensor_node.h
for f in streetlight_monitor.ino street_logic.h light_chip.h config.h sensor_link.h; do cp "firmware/streetlight_monitor/$f" "$out"; done
cp tests/fake_node/*.h tests/test_sketch.cpp "$out"
g++ -std=c++14 -O1 -Wall -Wextra -I"$out" "$out/test_sketch.cpp" -o "$out/sketch"
"$out/sketch"
