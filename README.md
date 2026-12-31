<div align="center">

<img src="assets/branding/lost-banner.png" alt="LOST — Defend the Camp, promotional cover art" width="100%">

<br>

**A three-lane survival strategy game built with C++ and OpenGL.**

*The island is not finished with you.*

<img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-315d80?style=flat-square&logo=cplusplus&logoColor=white">
<img alt="OpenGL 3.3" src="https://img.shields.io/badge/OpenGL-3.3_Core-416b50?style=flat-square&logo=opengl&logoColor=white">
<img alt="GLSL" src="https://img.shields.io/badge/GLSL-Shaders-52634b?style=flat-square">
<img alt="CMake" src="https://img.shields.io/badge/CMake-Build-9b7949?style=flat-square&logo=cmake&logoColor=white">

[Gameplay](#defend-the-camp) &nbsp;·&nbsp; [Cutscene](#the-island) &nbsp;·&nbsp; [Engineering](#behind-the-renderer) &nbsp;·&nbsp; [Build & Run](#build--run)

</div>

---

<div align="center">
  <img src="assets/branding/gameplay-preview.gif" alt="Animated gameplay demonstration of a late-wave battle with survivors moving, jumping, ducking and engaging enemies" width="100%">
  <sub>Actual OpenGL gameplay capture · scripted wave 3 test scenario · silent loop</sub>
</div>

---

## The island

A plane goes down. A group of survivors builds a camp on the beach, but the jungle holds new threats. With limited resources and three lanes to protect, deploying the right survivor at the right time is the difference between holding the camp and losing it.

**LOST — Defend the Camp** is a 2D educational computer graphics project inspired by the television series. Its characters, scenery, animation, text and UI are drawn from colored geometric primitives in C++, then rendered with OpenGL. The gameplay combines resource management, lane-based placement, automated combat and real-time defensive movement.

<div align="center">
  <img src="screenshots/01-main-menu.png" alt="LOST main menu, with start game, sound settings and exit" width="100%">
  <sub>Original game capture — the main menu</sub>
</div>

### The animated opening sequence

The 20-second animated introduction moves from the flight and crash aftermath to the beach camp, then into the jungle encounter.

| Flight 815 | Crash aftermath |
|:---:|:---:|
| <img src="screenshots/03-cutscene-flight.png" alt="The descending plane during the opening flight" width="460"> | <img src="screenshots/04-cutscene-crash-site.png" alt="Wreckage and survivors on the beach" width="460"> |
| **Building the camp** | **Leaving the beach** |
| <img src="screenshots/05-cutscene-beach-camp.png" alt="Camp setup with survivor dialogue" width="460"> | <img src="screenshots/06-cutscene-leaving-camp.png" alt="Survivors leaving the beach camp" width="460"> |
| **Something in the jungle** | **Survivors face the threat** |
| <img src="screenshots/07-cutscene-smoke-encounter.png" alt="The jungle smoke encounter" width="460"> | <img src="screenshots/08-cutscene-survivors-vs-enemies.png" alt="Survivors and attackers confront each other" width="460"> |

<details>
<summary><b>Final cutscene frame — retreat to the camp</b></summary>
<br>
<img src="screenshots/09-cutscene-retreat.png" alt="Survivors retreat as the attackers approach" width="100%">
</details>

---

## Defend the camp

<div align="center">
  <img src="screenshots/16-wave-3-combat.png" alt="Third-wave feature demonstration showing all three lanes, survivor cards, attackers, health bars and resources" width="100%">
  <sub>Wave 3 — staged combat demonstration using the game's real renderer</sub>
</div>

<table>
<tr>
<td align="center" width="33%"><b>3 LANES</b><br><sub>Select where to defend</sub></td>
<td align="center" width="33%"><b>3 SURVIVORS</b><br><sub>Build a balanced defense</sub></td>
<td align="center" width="33%"><b>3 WAVES</b><br><sub>Adapt to escalating threats</sub></td>
</tr>
</table>

### Choose your survivor

| Survivor | Role | Cost | Strategy |
|:---|:---|:---:|:---|
| **Jack** | Melee | 10 beer | Advances toward enemies and fights at close range. Available from the first wave. |
| **Kate** | Ranged | 20 beer | Throws knives toward attackers. Unlocks in wave 2. |
| **Sawyer** | Shield | 30 beer | A stationary defensive unit with extra health. Unlocks in wave 2. |

Face three enemy types — Widmore, Ben and the Smoke Monster — as wave sizes increase from 4 to 7 to 10 enemies. Defeated enemies drop beer pickups which survivors can collect by walking over them.

### The gameplay loop

| 01 — Assess the field | 02 — Select a lane |
|:---:|:---:|
| <img src="screenshots/10-wave-1-start.png" alt="Initial playfield, resources and locked survivor cards" width="460"> | <img src="screenshots/11-lane-selection.png" alt="Highlighted lane selected for placement" width="460"> |
| **03 — Deploy survivors** | **04 — Engage incoming enemies** |
| <img src="screenshots/12-wave-1-deployment.png" alt="Survivors deployed during wave one" width="460"> | <img src="screenshots/15-wave-2-combat.png" alt="Staged wave two combat with melee, ranged and shield units" width="460"> |
| **05 — Jump** | **06 — Duck** |
| <img src="screenshots/13-jump.png" alt="Selected survivors jumping during the gameplay demonstration" width="460"> | <img src="screenshots/14-duck.png" alt="Selected survivors ducking in their lanes" width="460"> |

### Controls

| Input | Action |
|:---|:---|
| **Left click** a lane | Select or deselect it |
| **Left click** a survivor card | Deploy into the most recently selected lane |
| <kbd>W</kbd> / <kbd>↑</kbd> | Jump with selected eligible survivors |
| <kbd>S</kbd> / <kbd>↓</kbd> | Duck with selected eligible survivors |
| <kbd>Esc</kbd> | Pause / resume |

### The interface

| Sound settings | Pause menu |
|:---:|:---:|
| <img src="screenshots/02-sound-settings.png" alt="Volume and mute controls" width="460"> | <img src="screenshots/17-pause-menu.png" alt="Pause overlay with continue, restart, and main menu" width="460"> |
| **Camp protected** | **Camp lost** |
| <img src="screenshots/18-victory.png" alt="Victory screen" width="460"> | <img src="screenshots/19-defeat.png" alt="Defeat screen" width="460"> |

<sub>All gameplay images are real captures from the original renderer. Advanced waves and result screens are staged test scenarios; the header is illustrative promotional artwork, not an in-game screenshot.</sub>

---

## Behind the renderer

The visual pipeline is entirely code-driven. Rather than importing sprite sheets for the scene, the game assembles colored vertices for characters, objects, terrain and text. Every frame, this geometry is streamed to a vertex buffer and rasterized with a GLSL shader pair.

```mermaid
flowchart LR
    I["Input & timing"] --> U["Game state & combat"]
    U --> D["Procedural drawing"]
    D --> V["Dynamic vertex buffer"]
    V --> S["GLSL shaders"]
    S --> O["OpenGL framebuffer"]
    U --> A["Optional audio"]
```

| Graphics / engineering concept | Implementation in the project |
|:---|:---|
| **Procedural geometry** | Triangles, rectangles, ellipses and thick lines construct characters, scenery and interface elements. |
| **Programmable pipeline** | Vertex and fragment shaders pass positions and colors through an orthographic transformation and output RGB colors. |
| **Transformations & projection** | GLM orthographic projection maps a logical 1280 × 720 world to the viewport; rotated/scaled plane geometry animates the intro. |
| **Time-based animation** | Frame delta controls movement, jump arcs, cutscene progress, and character animation. |
| **Collision & state** | Lane-aware movement, projectile hit detection, health, enemy waves, resource collection and outcome transitions. |
| **Window & interface** | GLFW handles input events; viewport scaling maintains the aspect ratio; the mouse is mapped back to logical game coordinates. |

### Source architecture

| Module | Responsibility |
|:---|:---|
| [`main.cpp`](src/main.cpp) | OpenGL context, shader setup, VBO/VAO, frame loop |
| [`game.cpp`](src/game.cpp) · [`combat.cpp`](src/combat.cpp) | State, enemy waves, combat, collision and resources |
| [`drawing.cpp`](src/drawing.cpp) | Immediate-style primitive and text geometry |
| [`characters.cpp`](src/characters.cpp) · [`scenery.cpp`](src/scenery.cpp) | Procedurally rendered world and units |
| [`cutscene.cpp`](src/cutscene.cpp) | Animated opening sequence and dialogue |
| [`playfield.cpp`](src/playfield.cpp) · [`screens.cpp`](src/screens.cpp) | Game HUD, menus and overlays |
| [`controls.cpp`](src/controls.cpp) · [`audio.cpp`](src/audio.cpp) | Player input and optional audio |

**Technology stack:** C++17 · OpenGL 3.3 Core · GLSL · GLAD · GLFW · GLM · miniaudio · stb_easy_font · CMake

---

## Build & run

Cross-platform source and build recipes are included for Windows, macOS and Linux. Install GLFW and GLM on your platform, then configure with CMake.

<details>
<summary><b>macOS — Homebrew</b></summary>

```bash
brew install cmake glfw glm
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix)"
cmake --build build --parallel
./build/lost_game
```

</details>

<details>
<summary><b>Linux — Debian / Ubuntu</b></summary>

```bash
sudo apt install build-essential cmake libglfw3-dev libglm-dev libgl1-mesa-dev
cmake -S . -B build
cmake --build build --parallel
./build/lost_game
```

</details>

<details>
<summary><b>Windows — Visual Studio & vcpkg</b></summary>

Install Visual Studio 2022 with C++ development tools, CMake and vcpkg. Set VCPKG_ROOT to the vcpkg installation, then use PowerShell from the project root.

```powershell
& "$env:VCPKG_ROOT/vcpkg.exe" install glfw3:x64-windows glm:x64-windows
cmake -S . -B build -A x64 "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
.\build\Release\lost_game.exe
```

</details>

For detailed setup and optional audio, see [Build instructions](BUILD.md).

### Validation

| Check | Result |
|:---|:---|
| Core logic tests | 12 / 12 passed |
| Headless Linux OpenGL rendering | 19 / 19 frames reproduced |
| Native Windows, macOS and Linux desktop builds | Pending verification |

The included [CI workflow](.github/workflows/build.yml) is configured to compile and run core tests on all three operating systems. The headless capture checks do not constitute a full playthrough or native desktop validation. See [recovery notes](RECOVERY.md) for context.

---

## Credits

An educational computer graphics **team project**, inspired by LOST. All artwork seen in the actual gameplay frames is rendered by the project code. The cover is separate promotional illustration. The game is an unofficial fan project, not affiliated with the television series or its rights holders.

Third-party library notices remain in their supplied files. Original audio credits are in [`assets/audio/ORIGINAL_CREDITS.txt`](assets/audio/ORIGINAL_CREDITS.txt); audio binaries are omitted from this repository pending redistribution-rights review.

<div align="center">

**Defend the camp. Survive the island.**

</div>
