# LOST — Defend the Camp

**A 2D survival strategy game built from scratch with C++ and OpenGL.**

Defend a beach camp across three enemy waves. Collect resources, deploy survivors across three lanes, and time jumps and ducks to keep the camp protected.

## Gameplay
- Three survivor roles: melee, ranged, and stationary shield.
- Three increasingly difficult waves and resource-based purchases.
- An animated introductory cutscene, procedural environments and characters.
- Pause, victory, defeat and sound-settings screens.

## Controls

| Input | Action |
| --- | --- |
| Left click a lane | Select or deselect a lane |
| Click a survivor card | Place the survivor in the most recently selected lane |
| W / Up | Jump with selected eligible survivors |
| S / Down | Duck with selected eligible survivors |
| Esc | Pause / resume |

## Engineering
C++17, OpenGL 3.3 Core, GLSL, GLAD, GLFW, GLM, miniaudio and stb_easy_font. The renderer generates colored triangles for scenery, characters, text and effects, and uploads them through a vertex buffer. An orthographic projection and aspect-preserving viewport map the logical game world to the window.

| Module | Responsibility |
| --- | --- |
| main.cpp | OpenGL context, shaders, frame loop, input mapping |
| game.cpp | World state, units, reset and movement rules |
| combat.cpp | Enemy waves, combat, collision, resources and win/loss |
| controls.cpp | Lane selection helpers, placement, jumping and ducking |
| drawing.cpp | Primitive geometry and text |
| characters.cpp / scenery.cpp | Procedural characters and environments |
| cutscene.cpp | Animated intro |
| playfield.cpp / screens.cpp | In-game UI, menus and overlays |
| audio.cpp | Optional audio playback and settings |

## Screenshots

![Gameplay demonstration](screenshots/16-wave-3-combat.png)

See [Gameplay gallery](GALLERY.md) for additional screenshots. Advanced-wave and outcome captures are staged feature demonstrations.

## Platform support

| Platform | Build instructions | Validation |
| --- | --- | --- |
| Windows | Visual Studio + vcpkg | Native build pending |
| macOS | Homebrew + CMake | Native build pending |
| Linux | CMake + system packages | Headless renderer and core logic tested; native GLFW build pending |

See [BUILD.md](BUILD.md) for build and audio instructions and [RECOVERY.md](RECOVERY.md) for the validation details. The included CI workflow is intended to compile and test all three platforms after publication.

## Attribution
Recovered from the supplied group project archive. Preserve the original team credit when publishing; individual contribution details and full team roster have not been verified. This repository is an educational fan project, unaffiliated with the owners of LOST. Existing third-party library notices are retained in their original files. Confirm team permission and rights to any media before public redistribution.
