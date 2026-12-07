#!/usr/bin/env bash
# make_gifs.sh -- turn the 720p renders into the GIFs shipped in assets/.
#
# Reads   : $HOME/ceres_workspace/manim-media/videos/{scenes_a,scenes_b}/720p30/ExNN.mp4
# Writes  : <repo>/assets/<name>.gif
#
# The animations are slowed 1.5x (setpts) so on-screen text can be read
# comfortably; 12 fps keeps the file size roughly the same as an
# un-slowed 18 fps encoding.
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
OUT="$(cd "$HERE/.." && pwd)"
V="${MANIM_VIDEOS:-$HOME/ceres_workspace/manim-media/videos}"
SLOWDOWN="${SLOWDOWN:-1.5}"
FPS="${FPS:-12}"

# scene:output-name pairs (the scene file is scenes_a for ex00-07, else scenes_b)
pairs=(
    scenes_a:Ex00:ex00-vector-operations
    scenes_a:Ex01:ex01-linear-combination
    scenes_a:Ex02:ex02-lerp
    scenes_a:Ex03:ex03-dot-product
    scenes_a:Ex04:ex04-norms
    scenes_a:Ex05:ex05-cosine-similarity
    scenes_a:Ex06:ex06-cross-product
    scenes_a:Ex07:ex07-matrix-multiplication
    scenes_b:Ex08:ex08-trace
    scenes_b:Ex09:ex09-transpose
    scenes_b:Ex10:ex10-rref
    scenes_b:Ex11:ex11-determinant
    scenes_b:Ex11LU:ex11-lu-reduction
    scenes_b:Ex12:ex12-inverse
    scenes_b:Ex13:ex13-rank
    scenes_b:Ex14:ex14-projection
    scenes_b:Ex15:ex15-complex
)

for entry in "${pairs[@]}"; do
    dir="${entry%%:*}"; rest="${entry#*:}"
    ex="${rest%%:*}"; name="${rest##*:}"
    src="$V/$dir/720p30/$ex.mp4"
    [ -f "$src" ] || { echo "missing $src -- render it first (see render.sh)"; exit 1; }
    ffmpeg -hide_banner -loglevel error -y -i "$src" \
        -vf "setpts=${SLOWDOWN}*PTS,fps=${FPS},scale=720:-1:flags=lanczos,split[a][b];[a]palettegen=max_colors=128:stats_mode=diff[p];[b][p]paletteuse=dither=sierra2_4a" \
        -loop 0 "$OUT/${name}.gif"
    echo "wrote ${name}.gif"
done
