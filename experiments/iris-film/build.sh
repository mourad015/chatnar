#!/usr/bin/env bash
# Builds and renders the film. Needs g++ (C++20, OpenMP), an AVX2 CPU, and ffmpeg to encode.
#   ./build.sh [width] [samples]     default 1920 8; try 480 2 for a quick preview
set -euo pipefail
cd "$(dirname "$0")"
W=${1:-1920}; SPP=${2:-8}; B=build; mkdir -p $B/frames; rm -f $B/frames/*.ppm
CXX="g++ -O3 -march=native -ffast-math -fopenmp -std=c++20"
$CXX sim.cpp -o $B/sim & $CXX render.cpp -o $B/render & $CXX audio.cpp -o $B/audio & wait
$B/sim $B                                   # physics -> beads.bin (1.1 GB) + impacts.bin
$B/audio $B/impacts.bin $B/iris.wav         # sound from the logged collisions
$B/render $B $B/frames "$W" "$SPP" 0 450
ffmpeg -y -framerate 30 -i $B/frames/f%04d.ppm -i $B/iris.wav -c:v libx264 -preset slow -crf 16 \
  -pix_fmt yuv420p -c:a aac -b:a 256k -movflags +faststart $B/iris.mp4
