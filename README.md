<div align="center">

# 🌄 Village & Town Scenario

### A C++ / OpenGL (GLUT) village story — compiled to WebAssembly and running in your browser.

[![Live Demo](https://img.shields.io/badge/▶_Live_Demo-Play_in_Browser-2ea44f?style=for-the-badge&logo=googlechrome&logoColor=white)](https://amitsami.github.io/Graphics-Project/)
[![C++](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](web/village_story_merged.cpp)
[![OpenGL](https://img.shields.io/badge/OpenGL-GLUT-5586A4?style=for-the-badge&logo=opengl&logoColor=white)](#how-it-works)
[![WebAssembly](https://img.shields.io/badge/WebAssembly-Emscripten-654FF0?style=for-the-badge&logo=webassembly&logoColor=white)](#build-from-source)
[![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)](LICENSE)

**No rewrite. No JavaScript game engine.** The original C++ OpenGL program is compiled as-is to WebAssembly and drawn on a WebGL canvas.

[**▶ Play the Live Demo**](https://amitsami.github.io/Graphics-Project/) · [Report an issue](https://github.com/ayan-biswas007/Graphics-Project/issues) · [Source code](web/village_story_merged.cpp)

<img src="docs/screenshots/village.png" alt="Village and Town Scenario — morning in the village" width="100%"/>

</div>

---

## 📖 About

**Village & Town Scenario** is a 2D animated village story written in C++ with classic OpenGL / GLUT. It follows a farming couple through one full day in their village:

- **Morning in the village** — the farmers leave home and walk down the winding village road, past the huts, the pond, the fields, the cows, the goats, the clothesline, the kite and the hot-air balloon.
- **Midday in the field** — they reach the paddy field and work under the sun, digging soil and planting seedlings, with the scarecrow watching over the crops.
- **Afternoon at the village market (haat)** — they arrive at the colourful market with its VEGETABLES, FISH and FRUITS stalls, buy items, and get their bags filled.
- **Evening walk back** — the couple heads back home along the village road as the day ends, and the story loops from the morning again.

The C++ source is in [`web/village_story_merged.cpp`](web/village_story_merged.cpp). The website compiles that same file to WebAssembly with **Emscripten** and runs it live on **GitHub Pages**, so anyone can watch the story in a browser without installing anything.

<div align="center">
<a href="https://amitsami.github.io/Graphics-Project/"><img src="https://img.shields.io/badge/Open_Website-→-2563eb?style=for-the-badge" alt="Open website"/></a>
</div>

---

## ✨ Highlights

| | Feature |
|---|---|
| 🎬 | Complete village story: morning village → field work → market → walk back home |
| 🧩 | Original C++ OpenGL/GLUT code compiled to WebAssembly, not rewritten |
| 🎨 | Rich procedural art: huts, trees, flowers, pond ripples, smoke, cows, goats, crops, scarecrow, stalls, bunting |
| 🧍 | Animated characters with walking, bending, digging and seed-planting poses |
| 🔤 | Built-in bitmap font for captions, market banner and stall signs |
| 🖱️ | One-click controls + keyboard shortcuts for the balloon, kite, pause and restart |
| 📱 | Canvas scales to your screen, with a fullscreen mode |
| ⚡ | Zero dependencies on the page — just HTML + JS + WASM |

---

## 🕹️ Controls

| Action | Button | Keyboard |
|---|---|---|
| Start / play the animation | ▶ **Play** | `s` |
| Pause / resume | ⏸ **Pause** | `S` (Shift + s) |
| Restart the story from morning | ↻ **Restart story** | `n` or `N` |
| Move / stop the hot-air balloon | 🎈 **Balloon** | `p` / `P` |
| Fly / stop the kite | 🪁 **Kite** | `q` / `Q` |
| Sound (desktop build only) | — | `t` / `T` |
| Fullscreen | ⛶ **Fullscreen** | — |

> **Tip:** Click the picture once, then use the keyboard. Keys are handled by the GLUT program itself, exactly like on desktop.

---

## 🖼️ Scenes

<div align="center">

| Village — morning walk | Paddy field — midday work |
|:---:|:---:|
| <img src="docs/screenshots/village.png" alt="Village scene" width="420"/> | <img src="docs/screenshots/field.png" alt="Field scene" width="420"/> |

<img src="docs/screenshots/market.png" alt="Village market scene" width="640"/>

*Village market (Gram-er Haat) — vegetables, fish and fruits stalls*

</div>

---

## 🚀 Run Locally

The site is static, but WebAssembly must be served over HTTP (opening `index.html` directly from disk will not work).

```bash
# 1. Clone the repository
git clone https://github.com/ayan-biswas007/Graphics-Project.git
cd Graphics-Project

# 2. Serve the folder (any static server works)
python3 -m http.server 8000

# 3. Open in your browser
#    http://localhost:8000/
```

Press **Start the story** (or `s`) and enjoy.

---

## 🛠️ Build from Source

Requirements:

- [Emscripten SDK](https://emscripten.org/) — tested with **3.1.74**
- Python 3 (for the post-build patch script)
- The source lives in [`web/`](web/)

```bash
# Activate Emscripten (example)
source /path/to/emsdk/emsdk_env.sh

# Compile C++ → WebAssembly
./web/build.sh
```

`web/build.sh` runs:

```bash
em++ web/village_story_merged.cpp web/shim/web_shim.cpp \
     -I web/shim -include web/pre.h \
     -O2 \
     -sLEGACY_GL_EMULATION=1 -sMAX_WEBGL_VERSION=1 -sMIN_WEBGL_VERSION=1 \
     -sALLOW_MEMORY_GROWTH=1 \
     -o game.js

python3 web/patch_esm.py game.js
```

Output: `game.js` + `game.wasm` at the repository root, loaded by `index.html`.

---

## 🧠 How It Works

The original code targets Windows + desktop OpenGL 1.x (`<windows.h>`, `<GL/glut.h>`, `PlaySound`). To run it unchanged in a browser, the project adds a thin compatibility layer under [`web/`](web/):

| Piece | Purpose |
|---|---|
| [`web/pre.h`](web/pre.h) | Redirects GL/GLUT calls to the shim via preprocessor macros |
| [`web/shim/windows.h`](web/shim/windows.h) | Minimal stand-ins for Windows headers and `PlaySound` |
| [`web/shim/mmsystem.h`](web/shim/mmsystem.h) | Audio stubs (browser sound is added by `index.html` with Web Audio) |
| [`web/shim/web_shim.cpp`](web/shim/web_shim.cpp) | Buffers immediate-mode geometry (`glBegin` / `glEnd`), keeps per-vertex colors, triangulates `GL_POLYGON` with ear clipping, batches triangles by color, draws points/lines and renders a 5×7 bitmap font for `glutBitmapCharacter` |
| [`web/patch_esm.py`](web/patch_esm.py) | Fixes legacy-GL helper ordering in the generated `game.js` when needed |

The result is real C++ / OpenGL code drawing through WebGL 1 — a good example of porting legacy graphics code to the web without a rewrite.

---

## 📁 Project Structure

```text
Graphics-Project/
├── index.html                     # Website shell, controls, styling
├── game.js                        # Emscripten JS runtime (built)
├── game.wasm                      # Compiled C++ program (built)
├── docs/
│   └── screenshots/               # README screenshots (village, field, market)
├── web/
│   ├── village_story_merged.cpp   # Original C++ OpenGL source (village story)
│   ├── pre.h                      # GL → shim macro redirects
│   ├── build.sh                   # Emscripten build script
│   ├── patch_esm.py               # Post-build patch for game.js
│   └── shim/
│       ├── web_shim.cpp           # Immediate-mode GL, polygon, point, line and font shim
│       ├── windows.h              # Windows header stubs
│       └── mmsystem.h             # Sound stubs
├── 02_field.cpp / 02_field.exe    # Related field program (desktop)
├── 03_market.cpp                  # Related market program (desktop)
├── LICENSE
└── README.md
```

---

## 🌐 Links

- **Live website:** https://amitsami.github.io/Graphics-Project/
- **Repository:** https://github.com/ayan-biswas007/Graphics-Project
- **Fork with hosting:** https://github.com/amitsami/Graphics-Project
- **Original C++ source:** [`web/village_story_merged.cpp`](web/village_story_merged.cpp)

---

<div align="center">

Made with ❤️ in C++, OpenGL and WebAssembly.

[⬆ Back to top](#-village--town-scenario)

</div>
