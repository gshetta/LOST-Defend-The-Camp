# LOST — Defend the Camp | Screenshot collection

19 PNG images at the original 1280 × 720 logical resolution. These frames were captured with glReadPixels from the game's actual C++ frame loop, procedural drawing functions and GLSL shaders running on an offscreen Mesa OpenGL core-profile context. Photorealistic mockups, generated artwork and compositing were not used on the screenshots.

**Capture notes:** The Windows GLFW window layer was replaced by a temporary headless EGL/input harness, and audio was disabled. The menu, settings, intro, early deployment, jump, duck and pause were operated by scripted inputs. Wave 2/3 combat and win/loss were captured using staged game states: the original update loop and renderer ran, but these are not evidence of a full consecutive three-wave playthrough. No changes were made to the source archive.

## Image guide

| File | Scene |
|---|---|
| 01-main-menu.png | Main menu |
| 02-sound-settings.png | Sound settings |
| 03-cutscene-flight.png | Opening flight |
| 04-cutscene-crash-site.png | Crash aftermath |
| 05-cutscene-beach-camp.png | Camp setup and survivor dialogue |
| 06-cutscene-leaving-camp.png | Survivors leave camp |
| 07-cutscene-smoke-encounter.png | Jungle encounter |
| 08-cutscene-survivors-vs-enemies.png | Character confrontation |
| 09-cutscene-retreat.png | Retreat |
| 10-wave-1-start.png | Initial playfield and locked roles |
| 11-lane-selection.png | Lane selection |
| 12-wave-1-deployment.png | Survivor placement |
| 13-jump.png | Jump mechanic |
| 14-duck.png | Duck mechanic |
| 15-wave-2-combat.png | Staged second-wave combat |
| 16-wave-3-combat.png | Staged third-wave combat |
| 17-pause-menu.png | Pause overlay |
| 18-victory.png | Victory screen, triggered in staged test |
| 19-defeat.png | Defeat screen, triggered in staged test |

The `screenshots/` folder and `GALLERY.md` are already in the repository root. GALLERY.md is an optional standalone Markdown showcase that you can merge into your README.

No audio is included. Preserve appropriate team attribution and review rights before publishing.
