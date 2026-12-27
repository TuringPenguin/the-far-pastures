# The Far Pastures checkpoint

**Milestone 2 · The First Harvest · ARCHITECT MODE · Chapter 13**

The Meadow is complete through G6.3. The first carrot loop is playable at `6684b49`. Run `./run.sh` and use the [code map](docs/code-map.md) to trace an action.

## Current evidence

- **Knowledge.** Aaron identified how an invalid column can alias the next row, separated soil and crop lifetimes, and chose to derive maturity from watered growth days. He implemented tilling, daily growth and harvesting with guidance on C member access and resetting a struct. Revisit those details unaided when adding the player.
- **Automation.** Aaron specified rejected actions and designed a whole-field check. Delegated work included SDL input, rendering, test expansion and separate compilation. The regression checks caught five deliberately faulty variants in temporary copies.
- **Product.** Pan, till, plant, water, advance days and harvest once per ripe carrot. Dry days pause growth. Replanting preserves same-day moisture. Progress lasts for one session. Player movement, pond collision and the research and travel parts of [The First Harvest](ROADMAP.md) remain open.
- **Next.** Decide how WASD, player position and camera follow interact at the field edges. Then implement one moving player with a placeholder shape and verify equal-duration paths before adding pond collision. See [chapters 13–15](FarPastures-Curriculum.md#2--the-first-harvest).

## Earlier learning evidence (December 24)

- **Knowledge.** Camera review reached Q30. G5.3 and P1.22 completed December 24. Independently explained inverse translation, half-open bounds, apparent motion, partial visibility and why fractional camera state must survive. Predicted selection under a stationary cursor. Wrote transforms and, with guided steps and corrections, checked picking with an output pointer and elapsed-time camera motion.
- **Gaps.** Distinguish float-to-int conversion, integer division and rounding on a new negative example. Revisit pointer assignment versus member access and lifetime during a real change. Normalization was applied through raymath. Independent implementation of normalization, allocation safety, SDL lifecycle and repeatable test design remains to be demonstrated.
- **Automation.** Delegated minimal build and window setup and parts of rendering and culling. Reviewed visible intervals, requested explanations and checked the running result. Next demonstrate a written acceptance contract and catch a faulty generated change with an independent oracle. No evidence yet of supervising parallel integration.
- **Product.** [Source](src/main.c) at `ff09b43` draws a culled 100 × 100 checkerboard, pans at 240 px/s with normalized WASD input and shares one rounded camera between drawing, culling and hover. `f1cc6b2` and `5b079f2` changed only the README.

## Decisions and risks

- Keep C17, CMake and macOS. Own game rules, mathematics and simulation. Delegate platform services to SDL3 with `SDL_Renderer` initially. The game and tests are separate [CMake targets](CMakeLists.txt). Only the game needs SDL3.
- The SDL3 game uses an 800 × 600 logical view, VSync with a 60 FPS fallback, and a 100 ms camera step cap. The field is a flat row-major array of 10,000 tiles with embedded crops. Space advances the whole field independently of frame timing.
- Keep one `far_pastures_core` static library for the game and tests. Revisit the build if iteration speed or tooling needs change.
- No confirmed gameplay defect in the recorded checks. Unbounded camera travel and integer range assumptions deserve a stress case. The permanent tests cover the core, leaving SDL event routing and the displayed harvest count for integration checks.

## Historical verification

| Evidence | Result on 2026-12-24 |
|---|---|
| Build | `cmake -S . -B build` and `cmake --build build` passed for raylib. |
| Isolated checks | Session reported 39 picker cases, nine simulated drawing checks and movement checks at 60 and 144 FPS. No permanent test target or CI in the repository. |
| Visual | Aaron confirmed WASD direction, consistent diagonal speed, hover while panning, changed selection beneath a fixed cursor, dark gray outside and no out-of-map highlight. |

## SDL3 build and verification

- `./run.sh` builds and launches `build/the_far_pastures`. SDL3 is the only graphics dependency.
- Both the game build and a separate headless build passed all seven CTest targets. A simulated SDL replay with a panned camera yielded one carrot on day seven. See [build instructions](AGENTS.md#engineering-and-evidence).
- Aaron confirmed tilling and the first harvest loop in play. Simulated 1× and 2× checks passed after enabling high-density output. Toolbar sharpness on the physical display remains unconfirmed.
- The interactive check caught tearing while panning. Aaron confirmed that enabling VSync resolved it. The fallback limiter was tested headlessly.

[Roadmap](ROADMAP.md) · [Reading guide](FarPastures-Jumping-Off-Points.md)
