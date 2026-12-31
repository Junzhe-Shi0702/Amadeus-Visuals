#!/bin/zsh
set -eu
cd "${0:A:h}/Film/Full"
mode=${1:-clip}
case "$mode" in
  build|clip|stills|album) ;;
  *) print -u2 'zsh demo.zsh [build|clip|stills|album]'; exit 2 ;;
esac
export FFMPEG_PREFIX=${FFMPEG_PREFIX:-/opt/homebrew/opt/ffmpeg}
[[ -f "$FFMPEG_PREFIX/include/libavcodec/avcodec.h" ]] || { print -u2 'Set FFMPEG_PREFIX to the FFmpeg installation.'; exit 1; }
mkdir -p build score review
python3 -B sample.py
python3 -B source/compile_sources.py
zsh source/build.sh source/main.mm build/feature 0
prefix="review/preview-$(date +%Y%m%d-%H%M%S)-$$"
case "$mode" in
  build) print 'Film/Full/build/feature'; exit 0 ;;
  clip) build/feature -w 640 -q 0 -n 1 -from 5610 -to 5730 -kbps 5000 -out "$prefix.mp4" ;;
  stills) build/feature -w 960 -q 1 -n 1 -frames 980,1200,1510,3800,5650,9020,13690 -out "$prefix" ;;
  album) build/feature -album -out "$prefix" ;;
esac
print "Film/Full/$prefix"
