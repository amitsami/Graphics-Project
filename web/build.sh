#!/usr/bin/env bash
# Build village_story_merged.cpp (OpenGL/GLUT) to WebAssembly for the browser.
# Needs Emscripten on PATH:  source /path/to/emsdk/emsdk_env.sh
set -euo pipefail
cd "$(dirname "$0")/.."

em++ web/village_story_merged.cpp web/shim/web_shim.cpp \
  -I web/shim -include web/pre.h \
  -O2 \
  -sLEGACY_GL_EMULATION=1 \
  -sMAX_WEBGL_VERSION=1 -sMIN_WEBGL_VERSION=1 \
  -sALLOW_MEMORY_GROWTH=1 \
  -o game.js

python3 web/patch_esm.py game.js
echo "Built game.js and game.wasm"
