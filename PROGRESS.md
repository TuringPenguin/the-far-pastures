# The Far Pastures checkpoint

**Milestone 2 · The First Harvest · Chapter 13 · Movement verification pending**

The Meadow is complete through G6.3. The first carrot loop is playable at `6684b49`. Run `./run.sh` and use the [code map](docs/code-map.md) to trace an action.

## Current evidence

- **Knowledge.** Aaron identified how an invalid column can alias the next row, separated soil and crop lifetimes, and chose to derive maturity from watered growth days. He implemented tilling, daily growth and harvesting with guidance on C member access and resetting a struct. Unaided transfer to another struct remains unverified.
- **Automation.** Aaron specified rejected actions and designed a whole-field check. Delegated work included SDL input, rendering, test expansion and separate compilation. The regression checks caught five deliberately faulty variants in temporary copies.
- **Last verified product.** Pan, till, plant, water, advance days and harvest once per ripe carrot. Dry days pause growth. Replanting preserves same-day moisture. Progress lasts for one session. That build predates player movement. Pond collision, research and travel remain open for [The First Harvest](ROADMAP.md).
- **Working tree, December 30.** Uncommitted changes already include a player, vector math, WASD movement, field bounds, camera follow, rendering and movement checks. CMake now lists eight tests including player_movement. The seven-test result below predates this work. Current builds, play and performance remain unverified.
- **Workflow decision.** Aaron chose active mentorship, deep systems investigations and selective source review with comprehensive architectural understanding. See the [development agreement](DEVELOPMENT.md). No new technical competency or successful unattended assignment was demonstrated by the documentation change.
- **Next.** ENGINEER MODE on assignment for [movement verification](#ready-for-delegation), then ARCHITECT MODE for [pond contact](#needs-a-decision).

## Work queue

[Milestone demo](ROADMAP.md#the-first-expedition) · [How to delegate](DEVELOPMENT.md#hand-off-work-while-away) · [Agent practice reading](FarPastures-Jumping-Off-Points.md#agents-and-evidence)

### Ready for delegation

#### Verify the movement already in the working tree · Chapter 13 · R2

- **Outcome.** Establish whether the player moves consistently and remains visible as the camera reaches the field boundary. Preserve the uncommitted work.
- **Scope.** Inspect player, camera, SDL integration and movement tests. Run both [builds and test suites](AGENTS.md#engineering-and-evidence). No source edits, collision, new controls or redesign.
- **Independent check.** At 160 px/s on open ground, one second of uninterrupted axial or diagonal movement should cover 160 px within floating-point tolerance at both 60 and 144 updates per second. Measure displacement length independently. Releasing input should leave position unchanged.
- **Return.** Give test discovery and results, the relevant diff locations and a short edge-of-field play check. Distinguish observed behavior from predictions. Report a minimal reproducer for any discrepancy. Leave fixes and disputed camera behavior for a separate decision.

### Needs a decision

- **Pond contact · Chapters 14–15 · R2.** Aaron chooses the player's collision footprint and the expected response at a touching edge and diagonal corner. Sketch one expected path before delegating. Keep the existing harvest playable.
- **Interaction · Chapter 19 · R2.** Decide whether walking changes tool reach and what happens when a click could talk to the botanist or till soil. Supply one competing-target example before implementation.

### Reserved for learning

None selected. A candidate is diagnosing a missed pond collision during a long frame. Offer it once the contact policy is clear. Chapters 14–15 remain available even if the entire feature is delegated.

### Ready for review

None yet. Attach the demonstration, relevant diff, evidence, open choices and gaps when moving an assignment here. Remove accepted work after recording significant results in the checkpoint.

## Earlier learning evidence (December 24)

- **Knowledge.** Camera review reached Q30. G5.3 and P1.22 completed December 24. Independently explained inverse translation, half-open bounds, apparent motion, partial visibility and why fractional camera state must survive. Predicted selection under a stationary cursor. Wrote transforms and, with guided steps and corrections, checked picking with an output pointer and elapsed-time camera motion.
- **Gaps.** Distinguish float-to-int conversion, integer division and rounding on a new negative example. Revisit pointer assignment versus member access and lifetime during a real change. Normalization was applied through raymath. Independent implementation of normalization, allocation safety, SDL lifecycle and repeatable test design remains to be demonstrated.
- **Automation.** Delegated minimal build and window setup and parts of rendering and culling. Reviewed visible intervals, requested explanations and checked the running result. Next demonstrate a written acceptance contract and catch a faulty generated change with an independent oracle. No evidence yet of supervising parallel integration.
- **Product.** [Source](src/main.c) at `ff09b43` draws a culled 100 × 100 checkerboard, pans at 240 px/s with normalized WASD input and shares one rounded camera between drawing, culling and hover. `f1cc6b2` and `5b079f2` changed only the README.

## Decisions and risks

- Keep C17, CMake and macOS. Own game rules, mathematics and simulation. Delegate platform services to SDL3 with `SDL_Renderer` initially. The game and tests are separate [CMake targets](CMakeLists.txt). Only the game needs SDL3.
- The SDL3 game uses an 800 × 600 logical view, VSync with a 60 FPS fallback, and a 100 ms camera step cap. The field is a flat row-major array of 10,000 tiles with embedded crops. Space advances the whole field independently of frame timing.
- Keep one `far_pastures_core` static library for the game and tests. Revisit the build if iteration speed or tooling needs change.
- No confirmed gameplay defect in the recorded checks. Recheck the earlier camera travel and integer range concerns against the new follow behavior. The permanent tests cover the core, leaving SDL event routing and the displayed harvest count for integration checks.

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
