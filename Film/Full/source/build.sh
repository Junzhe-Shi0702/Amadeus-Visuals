#!/bin/zsh
set -eu
cd "${0:A:h}/.."
/usr/bin/clang++ -std=c++20 -DMODELS=1 -fobjc-arc -fno-math-errno -O${3:-2} -DNDEBUG -Wall -Wno-unused-function -Wno-missing-braces -Wno-unused-variable -Wno-deprecated-declarations -I${FFMPEG_PREFIX:-/opt/homebrew/opt/ffmpeg}/include -L${FFMPEG_PREFIX:-/opt/homebrew/opt/ffmpeg}/lib -lavcodec -lavformat -lavutil -lswscale -framework CoreText -framework Foundation -framework Metal -framework CoreGraphics -framework ImageIO -framework UniformTypeIdentifiers "${1:-source/main.mm}" -o "${2:-build/feature}"
