#!/usr/bin/env bash
# render.sh FILE SCENE...   -> renders low quality mp4 into media dir
export TMPDIR=$HOME/ceres_workspace
export XDG_CACHE_HOME=$HOME/ceres_workspace/.cache-manim
mkdir -p "$TMPDIR" "$XDG_CACHE_HOME" "$HOME/ceres_workspace/manim-media"
source /storage/hot/ml-envs/manim-activate.sh >/dev/null 2>&1
QUALITY="${QUALITY:--ql}"
exec manim "$QUALITY" --media_dir "$HOME/ceres_workspace/manim-media" --disable_caching "$@"