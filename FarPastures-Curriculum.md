# The Far Pastures

A curriculum in C17, computer graphics, systems design and AI-assisted engineering, organized around a pastoral science-fiction game.

## Current checkpoint

Resume from [PROGRESS.md](PROGRESS.md), the single live record of decisions and evidence. The SDL3 game is the default build. Use [M0–M9](#sdl3-migration) as a migration case study. [G6](#terrain-and-tilling) starts the terrain work. The camera review is available for transfer. No restart is needed.

[Product roadmap](ROADMAP.md) · [Operating modes](AGENTS.md) · [Study guide](FarPastures-Jumping-Off-Points.md) · [Agent practice](#agent-practice) · [Verification](#verification-plan) · [Technical exercises](#technical-exercises)

## How to learn and build

Understand each important decision personally. Implement a representative example of each important technique. Automate further applications once their educational return falls. Give equal standing to technical competence, directing agents, finishing a playable game and independent judgment. A useful test of ownership is whether you can explain a decision, find where it lives, challenge a patch and recover when it fails.

**Why change the sequence?** The old progression put research in chapter 43, automated agriculture in 48, travel in 64 and systematic testing in 77. That postponed the hardest product question of all. Does learning something on another planet make tomorrow's work in the orchard more interesting? Test that in the second slice. Keep the hard problems of persistent worlds and scheduling for when a player has something worth leaving behind.

The old review earned its keep on inverse translation, visibility and grid boundaries. Repeating pixel arithmetic, opening a window by hand again or writing every tool variant offers little new evidence. Spending that time on a failing test, an ownership diagram or a counterexample to an agent's patch exposes different gaps. Retain one carefully chosen implementation even when an agent could produce it faster.

### Graduation and responsibility

| Category | Personal work | When to expand delegation |
|---|---|---|
| **A · Deep mastery** | Derive or explain the mechanism and implement a small example yourself. Prior evidence counts. A disposable experiment is enough when production would be premature. | Meet the relevant exercise's exit test unaided on a changed input or unfamiliar implementation. Keep the invariant and review responsibility. |
| **B · Guided engineering and delegation** | Specify the player outcome, choose among designs, supply an expected result and inspect a failure path. Pair on one integration point if unfamiliar. | Explain why the design fits and catch the listed failure. Delegate extensions under the contract. |
| **C · Aggressive automation** | Give the tool a narrow job, understand its effects and inspect its output. | Automate from the start. Retain the check below. Intervene on a failed check or a new policy decision. |

Apply the category to a decision or technique. For example the save schema is A, slot management is B and generating fixtures is C. Use only the exit test relevant to the current work. Progress on the game can continue while an unfamiliar technique remains a study item. If a later bug exposes a gap, return to one focused example. At the next session retrieve a rule without notes and at the next feature apply it in a new context, such as picking bounds reused for a building footprint.

| Category C work | What to verify before accepting it |
|---|---|
| Boilerplate, declarations, formatting, mechanical API replacements, repetitive platform glue and routine refactors | Review the scoped diff, compile with warnings, compare behavior and check failure returns against the actual API. |
| Build configuration, approved dependency setup, packaging scripts and continuous integration | Inspect versions, linkage and clean-build logs. Prove a deliberately failing local test fails the job. New dependencies and release policy stay with Aaron. |
| Test and benchmark scaffolding, debug overlays, log collection | Check discovery count, detect a known fault, verify output equivalence and exclude instrumentation from performance samples. |
| Content definitions, asset conversion and documentation maintenance | Spot-check an output against its source, verify rights, references, IDs and reproducibility. Reject invented controls or progress. |

### Sustainable sessions

In an ordinary **10-hour week**, start with about 3 hours of fundamentals and manual work, 2 of architecture, 3 of assisted delivery and 2 of testing, debugging and review. Borrow from integration for unfamiliar C lifetimes, or from study for playtesting near release. Measure actual effort on a few slices before forecasting. The earlier cumulative hour estimates are too uncertain to schedule content or predict agent savings.

In **3–5 hours**, take one behavior. Spend 30 minutes defining it, 45 on a prediction or small manual example, 60 on the narrowest change and 45 on review and demonstration. Use extra time for a failure case or playtest. If interrupted, leave a reproducible case and next action. Skip optional breadth without accumulating a backlog of missed drills.

At each substantial checkpoint record three separate observations in [PROGRESS.md](PROGRESS.md) when saving. **Knowledge** names an unaided result and a gap. **Automation** names a delegated task, an independent check and any intervention. **Product** states what a player can now do and which build or play evidence supports it. A maintenance session may leave a dimension unchanged. Avoid treating code volume, exercise counts or generated share as progress.

## Game design brief

The player starts with a small homestead in an agricultural research community. A day might include tending an orchard, repairing an irrigation pump, meeting a botanist and observing a distant planet through a village telescope. At the highest development level on each planet, the player can restore or build a permanent gateway. Each destination presents a distinct ecological problem. Existing homes and relationships persist.

The proposed design favors player-directed days, gradual scientific discovery, optional automation and long-term investment in a community. There is no mandatory combat or deadline. Use original characters, maps, narrative, music and artwork. The title, planet names, equipment and technical choices are provisional.

### Daily and long-term decisions

- **Today** choose among cultivation, gathering, social visits, repairs and exploration. Sell goods or reserve them for a project.
- **This season** improve the homestead, compare crop returns, learn local ecology and help residents finish shared facilities.
- **This planet** develop science, adapt equipment to local conditions and restore gateway infrastructure. Travel is reversible.
- **Across planets** bring knowledge home, exchange produce and establish specialized farms while earlier settlements remain accessible.

### Locations and visual direction

Place a farmhouse, orchard and workshop beside a village square. The cooperative handles produce and seed exchange. A botanical institute studies specimens. A library preserves local history. A geological survey station identifies minerals. A forest reserve supports foraging. The observatory and portal site connect scientific discovery to travel. Use solar roofs, moss on old machinery, illuminated greenhouses, small electric vehicles, wind turbines and distant planetary rings to establish a rural technological setting.

### Planet progression

| World | Landscape and community | Central problem | Research and equipment |
|---|---|---|---|
| Verdantia | Meadows, forests, rivers, engineers and naturalists | Establish a sustainable farm and restore the first gateway | Soil science, irrigation, composting, solar power, batteries, robotics and greenhouses |
| Pelagia | Islands, reefs, fishing villages and marine laboratories | Limited soil and fresh water | Desalination, hydroponics, floating farms, aquaculture, tidal power and marine processing |
| Solara | Canyons, deserts and groundwater survey stations | Water scarcity and extreme heat | Atmospheric water capture, precision irrigation, thermal storage, soil restoration and underground farms |
| Borealis | Glaciers and geothermal valleys with isolated research outposts | Short growing seasons | Insulation, heating, artificial light, vertical farming and climate regulation |
| Luminara | Luminous forests and research colonies | Unfamiliar ecological relationships | Alien horticulture, environmental adaptation, remote laboratories and advanced gateways |

Develop Verdantia first. Aim for one connected story across Verdantia and Pelagia in the initial release. The other worlds are expansion candidates. Test portal travel with two tiny maps before investing in second-world content.

### Technology trees

Treat the following as proposed prerequisite graphs. Independent paths may converge. Each unlock should change a decision the player can make.

| Discipline | Paths and dependencies | Practical evidence |
|---|---|---|
| Agriculture | Basic cultivation branches into soil science, irrigation and botany. Advanced cultivation, automatic watering and crop adaptation converge on greenhouse farming, then hydroponics and alien cultivation. | Compare plots, harvest crops, submit specimens and grow a crop outside its normal season. |
| Mechanical engineering | Hand tools lead to mechanical tools and powered machinery. Harvesters lead to robots. Processing equipment leads to advanced manufacturing. Both support autonomous farms. | Repair a machine, build a motor and complete a supervised harvest. |
| Energy | Electricity unlocks solar and wind generation. Storage and distribution support geothermal and tidal systems, then advanced storage. | Supply a pump through a period without generation. |
| Planetary science | Astronomy branches into surveys and portal archaeology. Navigation and gateway engineering converge at calibration, followed by travel and interplanetary logistics. | Map a destination, manufacture components and restore a community gateway. |

Use observations, samples, experiments, specialist relationships and community projects as research requirements. Ensure every mandatory prerequisite can be obtained before its own unlock. Keep core access independent of romance.

### Development levels on each planet

| Level | Theme | Completion evidence |
|---|---|---|
| 1 | Arrival | Establish shelter and a functioning plot. |
| 2 | Adaptation | Demonstrate a cultivation technique suited to local conditions. |
| 3 | Development | Construct and power local infrastructure. |
| 4 | Mastery | Complete the planet's scientific and community projects. |
| 5 | Portal activation | Supply components and energy, calibrate the destination and enable return travel. |

## Architecture and boundaries

Target single-player desktop macOS with C17 and minimal CMake. Use SDL3 for platform services and initially `SDL_Renderer` for 2D. The 800 × 600 prototype has an orthogonal world, 32 × 32 pixel tiles, an unbounded panning camera and a bounded 100 × 100 map. Retain continuous positions and tile-based interactions. Plan for original sprites and simple collisions. Reconsider the renderer only if a measured constraint or required effect justifies it. Image, font and audio helper libraries are later choices.

```text
window events + held input + elapsed time (SDL3)
        ↓ translate to game units, reject margins, identify actions
camera and picking (plain C) → requested action and target
        ↓
game rules + owned state (plain C) ← commands and ticks from headless tests
        ↓ read-only view
presentation (SDL_Renderer, later audio and UI)
```

Keep handles, event structures, clock reads and drawing out of rule functions. The app owns platform resources and their failure paths. The game owns camera math, state, time policy, simulation, identity and save semantics. Readers borrow state for a defined lifetime. Resolve input against a documented camera snapshot. Drawing may derive a cache but cannot advance a crop. Start with functions and a small shared C target when tests need it. Defer an engine, generic backend interface, ECS, job system and scripting runtime until a concrete requirement outweighs their cost.

For a significant decision Aaron records the workload, invariant, options, cost in bytes or time, chosen rationale, disconfirming test and trigger to reconsider. Keep unsettled choices open. Prefer small reversible trials when evidence is weak.

## SDL3 migration

The December 25 discussion becomes a permanent, bounded chapter between G5 and G6. **M numbers refer to migration exercises**, independent of milestone numbers. Group them into working changes. Verify behavior against the [Meadow acceptance cases](#meadow-acceptance-cases). Only the SDL3 implementation is maintained. Keep tilling, resize features and a simulation clock separate.

**M0 · B · Write the parity contract first.** On a display with 2× pixel density an 800 × 600 window in window coordinates might have 1600 × 1200 output pixels. A fixed 800 × 600 logical canvas keeps the current view and may require bars. A native-pixel view with 32-pixel tiles can reveal more land and change apparent tile size. Which coordinate policy preserves the intended experience, and what observation would falsify it? Aaron chooses the policy and supplies a failing example. Recommend fixed logical coordinates for parity. Decide how cursor fractions, margins, frame pacing and pauses are handled. Separate actual observations from predictions on unavailable hardware.

| ID and class | Work and exit evidence |
|---|---|
| M1 · C · Dependencies | Delegate Homebrew and CMake discovery and linking with `SDL3::SDL3`. Verify the installed package, C17 and a clean build. Check that the game links SDL3 and the tests build with `-DBUILD_GAME=OFF` and no graphics dependencies. |
| M2 · B · Lifecycle | Draw ownership from initialization through window and renderer creation to reverse cleanup. Delegate startup and error reporting. Trace a failure after partial acquisition and normal quit, each resource released exactly once. |
| M3 · B · Events | Compare an explicit polling loop with callbacks. Prefer the simple loop for the existing control flow. Explain draining a queue, close and Esc, and test quit during movement. |
| M4 · B · Input | Contrast held WASD with button-down events. Map window samples or events into render coordinates once. Reject invalid positions including fractional negatives before truncation. Demonstrate focus loss, opposite keys, stationary hover and scale agreement. |
| M5 · A · Timing | Derive seconds from successive nanosecond readings and calculate displacement by hand. Keep frame pacing separate from elapsed time. Predict normal, zero and stalled frames, specify the stall policy and check the units in a trace. |
| M6 · A · Vectors | Replace the raymath dependency with a small C normalization example. Aaron handles zero and diagonal input, then checks an unfamiliar vector and explains why rounding belongs after accumulation. Delegate call-site rewiring. |
| M7 · B · Rendering | Delegate clear, visible tile fills, orange outline and presentation on the main thread. Trace a partial row from world to display. Confirm drawing, culling and picking use the same rounded camera. |
| M8 · A · Equivalence | Author a boundary oracle before delegation. Compare old and new helpers on fixed traces and run the play checks below. Detect a deliberately wrong rounding or edge rule. Record unresolved differences. |
| M9 · B · Review | Independently trace one frame and one shutdown. Verify a headless test can run without a window, examine linkage, remove stale setup guidance and explain why no second rendering backend is needed. Accept parity or specify the smallest remaining repair. |

## Terrain and tilling

**G6 · ARCHITECT MODE.** Compare storage for 10,000 cells, single clicks, visible-row traversal and a possible future moisture scan. A fixed array and a contiguous flat allocation both offer O(1) lookup and row-major traversal. At a hypothetical 8 bytes per tile both need 80,000 bytes of elements. A 2D array gives `map[row][column]` and a known stride. A flat array makes runtime dimensions easier but requires correct `row * width + column` and allocation checks. Separate property arrays can reduce traffic for field-only scans at the cost of keeping indices synchronized. Storage duration is a separate choice. Measure `sizeof`, don't assume an enum width. Aaron chooses and gives the condition for revisiting.

**G6.1–G6.3.** Define the hoe transition table first. For tile-based layouts use `TerrainType` and `Tile`. Initialize grass once, outside the frame loop. Aaron implements one checked transition in plain C and a negative case. Delegate wiring the press event, terrain colors and repeated tests. Ensure a held button cannot paint the next tile when panning. Verify all unaffected cells. Keep water as a test fixture if the field is entirely grass.

## Agent practice

Treat supervision as a skill with its own evidence. **A** covers requirements, independent test design, debugging and review judgment. **B** covers planning and directing delegated changes. **C** covers executing repetitive checks and producing scaffolding. Increase autonomy only when you can reproduce a failure and reject a plausible wrong result. Use the same contract whether working solo, with a limited assistant or with several capable agents.

### A first work order

Draft the expectations yourself before showing an agent an implementation. For the port, one possible small task after M0 is to make selection checks repeatable.

> **Outcome.** Exercise the existing picker from a C test executable with no window. Keep the application playable.
>
> **Contract.** Given integer screen and rounded camera pixels and positive sizes within representable arithmetic, return a valid cell exactly inside the map. On failure leave the output untouched.
>
> **Scope.** Share the production helper, add CTest registration and focused cases. Keep SDL events, terrain storage, new frameworks and unrelated refactors out. Stop if extraction changes the API or requires a new library.
>
> **Evidence.** Show a failing boundary case against a disposable faulty version, then passing output against the shared helper. Report commands, test count, changed files and remaining gaps.

Supply the relevant function, build target and decisions. Withhold one independently computed example for review. An agent can copy a bug into both code and expectations. A withheld case gains its value from a separate derivation. Change one variable at a time when investigating a mismatch.

### Progression of delegated responsibility

| Milestone | Exercise | Evidence for increasing autonomy |
|---|---|---|
| 1 · Specification | Translate “same feel” into units and examples. Split build glue, pure math and visual parity. Audit AGENTS.md for stale raylib rules. Give only necessary context. Compare a manual edit, a compiler-assisted rename and an agent patch. | Detect a successful build that still selects the wrong tile. Explain which work was fastest to do directly including review time. |
| 2 · Test-driven development | Before integration, write one failing crop transition test. Implement the minimum rule, then refactor while green. Delegate input and feedback. Generate action sequences and reduce one failing sequence to a regression. | Reject a patch that awards the harvest twice, even when its own tests pass. |
| 3 · Independent review | Author a tiny versioned save fixture from the schema. Have one implementation written from the contract and review the diff yourself before a separate review pass sees the author's explanation. | Catch an omitted field by comparing the next simulated day. Show the last good save survives rejection. |
| 4 · Context management | Freeze a small prerequisite interface. Give separate tasks to a graph validator and a journal view. Send each the contract and relevant files. Refresh context after a change. | Integrate in either order against a fixture. Catch a stale assumption about “all” versus “any” prerequisites. |
| 5 · Parallel work | With parallel work authorized, assign one writer per disjoint file set, a common fixture, one integration owner and a merge order. Split power allocation from hauling. | Reproduce a conflict that neither component test covers, such as power loss after reservation. Resolve ordering in the specification and replay the joint trace. |
| 6 · Competing proposals | Give two independent approaches the same seed set and reachability contract. Compare repair versus rejection on failures, worst observed retries, complexity and ease of diagnosis. | Reject both if neither preserves the authored gate. Keep the simple authored fallback. |
| 7 · Optimization | Specify a workload and budget before requesting a faster scheduler. Keep the slow reference and withhold a stress trace. | Demonstrate matching state and a repeatable improvement including memory cost, or decline the optimization. |
| 8 · Drift and debt | Trace one relationship change from dialogue to save. Look for duplicate rules, stale instructions and generated abstractions. Record cost, owner and revisit trigger for deferred debt. | Remove one redundant path under regression tests or justify retaining it. Explain unfamiliar generated code unaided. |
| 9 · Supervised delivery | Delegate a release candidate checklist and packaging. Retain release authority and test the artifact from a clean environment. | Distinguish CI success from player success. Reproduce one failed installation or upgrade, then document rollback. |

**When delegation fails.** Stop expanding the diff. Save the smallest input, expected result, actual result and tool versions. Classify the fault as specification ambiguity, stale context, implementation, build environment or a bad test. Check the oracle first. Isolate the failing change, preserve unrelated work, repair the contract and retry with a smaller write scope. If diagnosis costs more than the change, take the core back or use a deterministic tool. Keep a regression. Review repeated failures before increasing autonomy again.

## Verification plan

Aaron defines significant invariants and acceptance cases before implementation. Use representative partitions, metamorphic properties (predict how the answer changes under a transformed input), and independent references. Compare a new implementation to the old one for compatibility and to a separate model for correctness. A disagreement needs diagnosis even when the old behavior wins a snapshot test.

### Meadow acceptance cases

| Layer | Predictions and checks |
|---|---|
| Picking | On each axis hold the other valid. With 32 px tiles and a 3200 px extent, world coordinates −1, 0, 31, 32, 3199, 3200 px give invalid, 0, 0, 1, 99, invalid. Check corners, an invalid output sentinel, negative cameras and a 5 × 3 map of 48 × 16 px tiles. |
| Culling | Compare against a simple scan of all tile intervals for positive overlap. At X = 16 and 17 px with an 80 px view expect [0,3) and [0,4) columns. A fully disjoint view yields zero tiles. At the origin the full view contains 25 × 19 tiles. |
| Movement | From rest with constant unit input for 1 s at 240 px/s, predict length 240 px at 60 and 144 equal steps. Compare with an explicit tolerance, e.g. 0.01 px for this short trace. Zero input stays put. Include reverse, diagonal and opposing keys, uneven frames and a stalled frame. |
| Shared transform | Camera (40,25) px and cursor (63,39) px select (3,2). Pan right 32 px under the same cursor to select (4,2). At camera X = 31.8 and cursor X = 0 the drawn left edge and pick must agree on column 1. Try one sample just outside the logical viewport where the underlying world would be valid. |
| Window and input | Launch, close and quit with Esc. Verify WASD direction, focus changes, dark gray beyond the map, green checkerboard, orange outline only inside and correct partial tiles. Check scaled output and margins on available displays. Record window, logical and output sizes. Headless tests cannot establish visual parity. |
| G6 change | One press on grass changes exactly the selected cell. Repeating there, pressing on water or outside, or holding while moving must cause no additional change. Compare the entire field before and after, pan away and back, then repeat near every edge. |

### Evidence as the game grows

1. **Build and discovery.** Configure and compile using [AGENTS.md](AGENTS.md). Add target-local warnings such as `-Wall -Wextra -Wpedantic` for Clang. Register a small C executable with CTest early. Confirm discovery and failure propagation with an intentional local fault. Keep checks active in release test builds. Add CI when the first repeatable test lands. Record compiler, CMake, dependencies, configuration and seed. Rebuild from a fresh directory. A repeatable recipe alone cannot establish byte identity.
2. **Boundaries and memory.** Test pure functions, then input-to-action integration and a headless scenario. Exercise failure cleanup, invalid sizes and bounds under AddressSanitizer and UndefinedBehaviorSanitizer where supported. Run ThreadSanitizer separately if introducing threads. Investigate warnings and traces. Absence of a report covers only exercised paths.
3. **Properties and replay.** Generate bounded inputs from recorded seeds. Try translating camera and cursor by opposite integer deltas while both samples remain valid. Selection must stay constant. For simulation log initial state, tick-indexed commands, seed and rule version. Compare canonical fields after each tick under different rendering cadences. Exclude pointers, padding and presentation. Define the supported determinism scope before promising cross-platform equality.
4. **Failure and regression.** Minimize the first divergent trace, add a failing test, fix it and confirm both the regression and the main loop. Check save fixtures, inventory conservation, one-time rewards, legal occupancy, graph reachability and away-time equivalence at their respective milestones.
5. **Performance and acceptance.** Establish budgets from player needs. Warm up optimized builds on fixed hardware, repeat representative and stress runs, compare outputs and report median, tail time, memory and variability. Separate CPU, GPU and waiting. A faster wrong result fails.

Report compilation, passing checks, observed gameplay, coverage and missing cases, measured performance and architectural review independently. Include commands, environment, outcome and remaining uncertainty. A green test suite with no coverage of the failure mode leaves the claim open.

## Technical exercises

The original 79 chapter numbers are stable references, grouped here by the first substantial use of each technique. The [roadmap](ROADMAP.md) supplies dependencies and play criteria. Use a row when its question arises. Rows marked optional are investigations outside the required product path. Earlier prototypes may need only a constant or a single flag. Each A row calls for one personal implementation or experiment. For B, design and review the described work. Use the C defaults above throughout.

### 1 · The Meadow

Use the migration to test what the platform should own. See [M0–M9](#sdl3-migration), then G6. A good transfer problem combines a negative camera, rectangular tiles and a high-density display in a single trace.

| Chapter and category | Representative exercise | Evidence to graduate |
|---|---|---|
| 1 · B · Pixels and raster displays | Trace one frame from RGBA clear through tile fills, outline and presentation. | Explain an invisible highlight drawn in the wrong order and locate the last valid pixel. |
| 2 · A · Coordinate systems | Derive forward and inverse affine transforms including a positive zoom. Compose translation and scaling in both orders. | Predict which world point stays under the mouse, then expose an early-rounding error. |
| 3 · B · Cameras | Separate follow, clamping and optional smoothing from free pan. Reuse Q23–Q28 when following a player. | Predict a world wider but shorter than the view. Reject a clamp with inverted bounds. |
| 4 · A · Visibility and clipping | Intersect half-open intervals. Compare visible ranges to a brute-force rectangle scan. | Find a building crossing the viewport with all corners outside. Explain clipping versus culling. |
| 5 · A · Grid coordinates | Use G1–G5 evidence. Transfer the checked conversion to a rectangular grid. | Distinguish integer division, float conversion, floor and rounding on negative inputs. |
| 6 · A · Arrays and memory | At G6 derive addresses and bytes. In a small allocation lab validate dimensions and multiplication before allocation, borrow a row, then release once. | Sketch stack and heap lifetimes, find a dangling alias and handle allocation failure without leaking. |
| 7 · A · Terrain representation | Implement the grass transition and distinguish terrain, occupancy and per-type metadata. | Show how a tree can block walking on grass without destroying the soil, and how a rejected action preserves it. |
| 8 · B · Mouse interaction | Specify hover versus press versus drag. Delegate highlighting and click routing. | Show one press cannot change two tiles while panning or act through a menu. |
| 10 · B · Organizing a C application | Design a minimal C boundary using headers, translation units, internal linkage and narrow inputs. Delegate CMake edits. | [Trace a harvest through the linker](FarPastures-Jumping-Off-Points.md#trace-a-harvest-through-the-linker) and show the headless target needs no platform handle. |
| 12 · A · Vectors | Use M6 to derive displacement and a unit vector from length. Compare zero, axial and diagonal motion. | Spot division by zero or a second speed multiplier in an unfamiliar implementation. |
| 77 · A · Testing | Build an independent picker oracle and write a regression for a deliberately broken edge in a fixture. | Demonstrate failure before repair and name a plausible bug the test still misses. |

**Depth lab.** Predict the stride in bytes for row and column scans. Compare a small map and one exceeding cache capacity with the same checksum. Trace loads through cache lines, pages and the translation lookaside buffer. Inspect optimized assembly for a removed loop or vectorized reduction. Explain a surprising result before recommending a layout. Revisit with real crop workloads in chapter 73.

### 2 · The First Harvest

First exercise a plot with explicit day advancement. Add movement and a pond, then join the plot to the early expedition. Choose a tick size and rules for simultaneous watering, growth and harvest. A daily crop event need not run at movement frequency. Start with one unlock flag, a device rule and two tiny in-memory maps. Chapter 60 becomes a full design problem only when travel persists.

| Chapter and category | Representative exercise | Evidence to graduate |
|---|---|---|
| 9 · A · The game loop | Implement a fixed-step accumulator with retained remainder. Compare explicit input sampling, simulation steps and interpolation. | Trace successive 16 ms frames at a 10 ms tick. Explain pause, a long stall and the cost of capping catch-up. |
| 11 · A · Game state | Define authoritative plot state, ordered commands and a pure update independent of drawing. | Replay the same actions with different render rates and find the first divergent tick after injecting a clock read. |
| 13 · B · Character movement | Specify player speed, facing, camera follow and which controls belong to free pan. | Check equal-duration paths and explain a camera jump at the map edge. |
| 14 · A · Geometric collision detection | Derive positive-area AABB overlap, contact normals and minimum separation on one axis. | Classify touching, penetrating, corner and initially overlapping boxes. Explain how contact policy changes sliding. |
| 15 · A · Tile-based collision | Implement candidate tile selection and axis resolution for a pond. | Construct a high-speed tunneling case. Compare bounded substeps with a swept test and predict corner behavior. |
| 16 · B · Textures and sprites | Describe texture ownership, atlas rectangles, alpha and filtering. Integrate one original frame. | Identify a seam while panning and verify cleanup after load failure. |
| 17 · B · Character animation | Define idle, walk and tool states with interruption rules. Delegate additional frames. | Interrupt watering and show that replaying animation cannot duplicate a simulation effect. |
| 18 · B · Rendering layers | Specify ground, objects and canopy layers with contact-point ordering. | Walk in front of and behind a tree. Resolve ties deterministically. |
| 19 · B · Interaction systems | Decide reach, facing, priority and UI focus for competing targets. | Reject a remote tool action and ensure talking to the botanist cannot also till. |
| 22 · B · Soil representation | Specify independent moisture, ground and irrigation state. | Compare adjacent plots and show a dry neighbor remains unchanged. |
| 23 · A · Crop representation | Separate a crop definition from one plant's age, stage and yield. Implement a small finite-state machine. | Draw legal transitions from memory and catch a repeated harvest or impossible stage. |
| 24 · B · Agricultural tools | Define hoe, seed and watering contracts before delegating tool adapters. | Reject invalid targets without spending seed or changing resources. |
| 25 · A · Crop growth simulation | Implement one watered-day growth rule and a harvest transition. Keep a simple reference trace. | Predict a missed day, a blocked harvest and a repeat attempt. Explain when elapsed days alone are insufficient. |
| 26 · A · Game time | Implement rollover with integer ticks and a single daily event. Define ordering at midnight. | Compare sleeping across midnight with stepping through it and locate a duplicate event. |

**Depth lab.** Compare constant velocity with a changing velocity under explicit and semi-implicit Euler updates in a small motion experiment. Halve the timestep, measure error against constant-acceleration motion and bound distance traveled per step relative to a tile. Decide whether the game needs either extra complexity.

### 3 · The Homestead

Define ownership of items and the transaction boundary before selling or saving. Compare a readable versioned format with a compact binary one on validation, size and migration cost. Keep stable identifiers independent of addresses. A whole-world rewrite is unnecessary to study a one-plot save.

| Chapter and category | Representative exercise | Evidence to graduate |
|---|---|---|
| 20 · B · Items and inventories | Specify item definitions, stacks, tool instances, durability and full-capacity behavior. | Reconcile every item across a partial transfer and cancellation. |
| 21 · B · Inventory interface | Delegate hotbar and chest views against the transaction API. | Close a chest during a drag and prove that no stack disappears or duplicates. |
| 27 · B · Seasons | Use a short test calendar for optional seasons, daylight and greenhouse exceptions. | Predict indoor and outdoor outcomes on the last day of a season. |
| 28 · B · Weather simulation | Specify optional seeded weather and rain's interaction with irrigation. | Replay a forecast after reload and verify that rain cannot double growth. |
| 29 · B · Currency and commerce | Design an atomic purchase using integer prices, affordability and capacity checks. | Test exact funds, overflow and full storage. Failure preserves both balances. |
| 30 · B · Agricultural economics | Compare two crops over the same land, labor and season budget. | Find a case where larger gross revenue leaves less money for the next planting. |
| 31 · B · Crafting | Describe a recipe with prerequisites, consumed inputs, duration and blocked outputs. | Trace cancellation and demonstrate each ingredient is consumed at most once. |
| 32 · B · Building placement | Specify occupancy, rotation, entrances and cost of a multi-cell structure. | Reject an overhanging final column without charging or partially placing it. |
| 33 · B · Domestic customization | Optional furnishing exercise. Decide when paths and furniture can share a cell. | Reject a layout that traps the player or blocks the only exit. |
| 34 · A · Serialization | Hand-encode one record, write its reader and migrate a v1 fixture to v2. Define field widths or text syntax, byte order, lengths, defaults and unknown versions. | Diagnose padding, stale pointers and invalid lengths. Compare the next harvest after migration with the expected one. |
| 35 · B · Save and load systems | Own the save policy. Delegate file operations, temporary writes, validation, slots and recovery. | Interrupt a write, truncate a file and reject a future version. Recover the last good farm without partial mutation. |

**Depth lab.** Trace process memory, buffered I/O, filesystem metadata and storage through a crash. Compare an interrupted process with a power failure. State precisely what a successful write, replacement and synchronization can establish on the supported platform. Inject failures at each boundary before promising durability.

### 4 · The Laboratory

Use the first two converging discoveries to justify a graph. Compare a direct check per unlock with a maintained index. Acyclic prerequisites alone cannot show a required sample is physically obtainable.

| Chapter and category | Representative exercise | Evidence to graduate |
|---|---|---|
| 37 · A · Graph theory | Represent dependencies with adjacency lists and a small matrix. Derive time and space in vertices V and edges E. | Explain why a sparse list traversal costs O(V + E) and when the matrix costs O(V²). |
| 43 · A · Technology as a graph | Implement topological ordering or DFS cycle detection, including a disconnected component. | Detect a self-loop, missing dependency and hidden cycle. Exhibit an acyclic but unreachable unlock. |
| 44 · B · Research progression | Specify evidence, experimental controls and a one-time reward that alters cultivation. | Compare two plots differing only by treatment. Reject duplicate submissions after reload. |
| 45 · B · Technology tree interface | Delegate a journal view showing requirements and evidence. Add a graph view only when useful. | Trace each displayed blocker to the rule that enforces it. |
| 55 · A · Ecological simulation | Optional ecology lab. Implement a bounded pollination or soil recovery model and vary the timestep. | Compare paired runs, spot an unstable population and explain a confounding variable. |

**Decision.** Keep one flag while there is one invention. Move to data-driven nodes only when the experiment reveals branching or a content validation problem. Ask what evidence would distinguish an effect of irrigation from a change in weather.

### 5 · The Automated Farm

Specify the order of generation, allocation, machine actions and delivery. Track units at each boundary. A 60 W pump operating for 30 minutes consumes 30 Wh before losses. Compare recomputing a small network on edits with maintaining incremental connectivity. Deletion changes the tradeoff.

| Chapter and category | Representative exercise | Evidence to graduate |
|---|---|---|
| 46 · A · Electrical networks | Implement connected components on a solar panel, battery and pump network. Compare BFS with union-find. | Predict a split after removing one edge and explain why simple unions cannot undo the join. |
| 47 · A · Energy simulation | Write one energy balance step with capacity, shortages, curtailment and explicit priority. | Reconcile opening energy plus generation with consumption, losses, spill and closing energy through a night. |
| 48 · B · Automated agriculture | Specify sensor thresholds, coverage and recovery for irrigation and processing. | Test saturated soil, overlapping pumps and loss of power midway through a cycle. |
| 49 · B · Agricultural robots | Describe a hauler's task states, charging, cargo and cancellation. | Block the route and recover cargo without issuing a second copy. |
| 50 · A · Task scheduling | Implement a queue with stable priorities and reservation release. Model a second robot in a fixture. | Produce a starvation or deadlock trace, then justify a fairness policy and its cost. |
| 51 · A · Programmable automation | Optional programming languages lab. Parse and evaluate a bounded sensor condition. | Reject malformed or over-budget rules and resolve conflicting commands predictably. |

**Depth lab.** Build a small event heap and compare O(log n) insertion and removal with a linear scan for a handful of tasks. Measure before adopting it. Explain when batching events with the same timestamp changes the result.

### 6 · The Second Planet

Separate player, planet and plot state. Decide what travels, what stays behind and how failure rolls back a transfer. Start with authored regions. Treat procedural generation as a proposed answer to a content problem. Exercise its algorithms on a small optional map.

| Chapter and category | Representative exercise | Evidence to graduate |
|---|---|---|
| 52 · B · Fishing | Optional fishing study. Specify timing and weighted regional catch tables. | Compare observed frequencies to expectations over many trials and flag impossible catches. |
| 53 · B · Livestock | Optional livestock study. Define feed, shelter and daily care rules. | Predict a skipped day and ensure reloading cannot grant extra produce. |
| 54 · B · Natural resources | Define a renewable grove and a finite mineral or sample source. | Check depletion, recovery and continued access to a required sample. |
| 56 · A · Randomness | Partition random streams by purpose. Implement a seeded sampling experiment and record the generator version. | Explain bias in a weighted choice and show cosmetic draws cannot move terrain. |
| 57 · B · Terrain generation | Delegate optional height and moisture fields. Compare interpolation, octaves and cellular rules. | Vary one parameter and predict a change in feature scale. Check boundaries between regions. |
| 58 · B · World generation | Specify generated surroundings and protected authored landmarks. | Reject a generated obstacle covering an arrival site. Preserve earlier saves when generation changes. |
| 59 · A · Generation validation | Implement flood fill from a landing zone. Bound retries and specify a deterministic fallback. | Produce a seed with an isolated gate and distinguish reachability from mere presence. |
| 60 · A · Representing multiple worlds | Implement two tiny independent worlds keyed by stable IDs and a transferable player record. | Mutate the same coordinate on both, unload one and detect a stale cross-world reference. |
| 62 · B · Planetary progression | Specify local and shared progression with the five design levels as a guide. | Prove a reachable route to activation without mandatory romance, automation or a deadline. |
| 63 · B · Portal activation | Design one-time activation, calibration, component and energy checks. | Fail one requirement, retry, then repeat activation without paying twice. |
| 64 · B · Interplanetary travel | Delegate travel using validated arrival, a return route and recovery on failure. | Block a landing, fail a load and save on arrival. Count exactly one player and one inventory. |
| 65 · B · Planetary specialization | Compare output under a common land, transport and energy budget. | Identify when importing a Pelagian crop beats growing it on Verdantia. |
| 66 · B · Interplanetary trade | Optional shipment. Specify in-transit ownership, capacity and retry behavior. | Reload during delivery and verify conservation across origin, shipment and destination. |
| 67 · B · Interplanetary agriculture | Specify a native crop, an imported sample and greenhouse adaptation. | Demonstrate the different result in each climate and a reason to return home. |

**Depth lab.** For a shipment that can be retried, draw event order and distinguish a repeated request from a second sale. Investigate idempotent receivers and causal ordering if the analogy helps. The game remains a local simulation.

### 7 · The Living Universe

Specify away-time semantics per subsystem before optimizing. Compare pause, exact ticks, event jumps and closed-form aggregation. Growth may aggregate until storage fills or a pump runs dry. Step to the next discontinuity and compare to a slow reference. Match the agreed semantics even where they deliberately differ from active play.

| Chapter and category | Representative exercise | Evidence to graduate |
|---|---|---|
| 61 · A · Inactive-world simulation | Implement one catch-up rule on a week-long trace with a known interruption. | Compare canonical end state and first difference against daily stepping. Explain simultaneous events. |
| 72 · A · Profiling | Profile idle frames, a busy farm and a world transition. Separate CPU time, elapsed time, stalls and tail latency. | Identify a bottleneck from measurements and design a test that could overturn the diagnosis. |
| 73 · A · Memory optimization | Compare arrays of structs and separate fields with equal work. Measure padding, locality, allocation churn and memory footprint. | Explain an observed difference using cache behavior or compiler output. Justify or reject a pool or arena. |
| 74 · A · Simulation optimization | Implement one spatial bucket index for nearby crops or entities and retain a linear oracle. | Compare sparse and crowded regions, object moves and stale entries. Include maintenance cost and worst-case clustering. |
| 75 · B · Rendering optimization | Delegate a measured rendering experiment with atlases, batching, render targets or culling. | Distinguish submissions from GPU work. Verify visual equivalence and compare timings as visible area changes. |
| 76 · A · Parallelism | In an isolated lab, partition a read-only snapshot, collect private results and merge in stable order. Compare with a lock-protected queue. | Identify a race and a lock-order hazard, explain synchronization and false sharing, compare serial output and overhead. Ship threads only with evidence. |

**Depth lab.** Bound theoretical speedup from the measured serial fraction, then include scheduling, memory bandwidth and synchronization. Compare with simply skipping inactive work. Keep SDL rendering on the main thread. A negative speedup is a useful result.

### 8 · The Settlement

Build on the botanist from the early expedition. Compare a short schedule table with an event queue. Choose stable identity and decide how dialogue, relationships and market changes persist. Take navigation earlier if the hauler needs it.

| Chapter and category | Representative exercise | Evidence to graduate |
|---|---|---|
| 36 · A · Entity management | Implement a small slot table with a generation counter. Compare growing arrays, pools and deferred deletion. | Reuse a slot and reject an old handle. Explain invalidation on reallocation and generation wraparound. |
| 38 · A · Pathfinding | Implement BFS on walkable tiles. Compare Dijkstra and A* on weighted roads, priority queues and admissible heuristics. | Reconstruct a route, show when fewer steps cost more and handle unreachable or newly blocked destinations. |
| 39 · B · NPC schedules | Specify a botanist's daily schedule with weather and interruptions. | Trace a missed appointment and a blocked route across midnight. |
| 40 · B · Dialogue systems | Define branching dialogue, flags, string lifetimes and text layout. Delegate repeated content. | Revisit a completed branch and test long text without invalidating state. |
| 41 · B · Relationships | Tie trust and preferences to shared activity and one economic response. | Show a meaningful change after reload while preserving a path independent of romance. |
| 42 · B · Quests and community projects | Specify a community project with predicates, state transitions and rewards. | Replay completion evidence twice and observe only one reward and one market change. |

**Decision.** A resident should change a choice on the farm. Test a single shared project before expanding the cast. Compare explicit predicates with subscriptions when new events affect multiple systems.

### 9 · Release

Begin basic feedback, accessibility, profiling and clean builds in earlier slices. Here integrate them and test a full journey. Choose minimum supported hardware, input paths, save policy and performance budget before declaring success.

| Chapter and category | Representative exercise | Evidence to graduate |
|---|---|---|
| 68 · B · Environmental animation | Delegate ambient motion such as wind, rain and machinery tied to observable conditions. | Disable effects and verify the same weather and harvest trace. |
| 69 · B · Lighting | Compare tint, light maps and optional shaders. Study alpha blending and attenuation on one greenhouse. | Check legibility at dawn, noon and night. Justify any rendering backend change with a demonstrated limitation. |
| 70 · B · Audio | Specify location ambience, repeated tool sounds, volume controls and resource lifetime. | Move indoors during rain, mute audio and check for lost gameplay cues or accumulating sounds. |
| 71 · B · User interface | Define focus, settings, readable layouts, keyboard navigation and redundant cues. | Complete a farm action without relying on color or sound alone. Check focus after closing a menu. |
| 78 · B · Game balancing | Observe first harvest and return travel. Compare manual versus automated farms, waiting, inflation and progression locks. | Find a forced strategy or dead end, change one parameter and repeat with another player. |
| 79 · B · Distribution | Choose supported builds, asset paths, licenses, upgrade policy and rollback. Delegate packaging and CI scripts. | Install cleanly, load an older save, finish the loop and recover from a missing asset. Document remaining risks. |

**Final recall.** Reconstruct the path from an input event to a saved, irrigated plot on another planet. Identify lifetimes, invariants, time units and failure recovery. Review an unfamiliar change to that path before reading the agent's explanation. Explain one decision you would now reverse and the evidence that changed your mind.

## Appendix A — Review I

Use individual parts for retrieval or diagnosis. Skip solved material. Positions use signed integer coordinates. Assume an upper-left origin, positive X right, positive Y down, no zoom or rotation, one pixel per world unit, and point objects unless stated otherwise. Camera position gives the world location of the upper-left screen pixel. Use integer division in C. Screen dimensions are positive. For code use these independent types.

```c
#include <stdbool.h>
typedef struct { int x, y; } Point;
typedef struct { int x, y; } Camera;
```

### I · Foundations

#### Q01 — Pixels
Consider a 1280 × 720 window.
1. How many pixels does it contain?
2. Where is the upper-left pixel?
3. Upper right?
4. Lower left?
5. Lower right?
6. Which pixel would you use as the approximate center? Is there a unique central pixel?
7. Why is (1280,720) invalid?

#### Q02 — Coordinate systems
1. Define a coordinate system.
2. What information defines the coordinate systems in this project?
3. What is an origin?
4. Define world space.
5. Define screen space.
6. Can one object have two coordinate pairs at the same instant?
7. Can a valid world point be outside the screen?
8. Why does positive Y point downward here? Is it required mathematically?

#### Q03 — Modulus
Consider `screen_x = world_x % 800`.
1. Tabulate outputs for 0, 200, 799, 800, 801, 1600 and 5000.
2. Identify two undesirable behaviors.
3. Why are they unsuitable for a scrolling farm?
4. Where would wrapping be desirable?

### II · Transformations

#### Q04 — Translation
The visible region starts at world (200,100).
1. Convert (200,100), (201,100), (200,101), (350,250), (750,450), (100,50) and (0,0) into screen positions.
2. Identify the operation.
3. Derive a general equation for both axes.
4. Which geometric properties are preserved?

#### Q05 — Inverse
The mouse is at screen (250,175). Camera is (1200,600).
1. Which world position is under the mouse?
2. Derive the inverse algebraically.
3. Give a farming application.
4. What should a world-to-screen-to-world round trip produce?

#### Q06 — C implementation
1. Implement `Point world_to_screen(Point world, Camera camera)`.
2. Implement `Point screen_to_world(Point screen, Camera camera)`.

### III · Cameras

#### Q07 — Representation
1. What does our camera represent?
2. Which geometric location does camera.x describe?
3. What does camera.y describe?
4. Why are two integers sufficient?
5. Identify the assumptions that allow this.
6. What additional state might zoom or rotation require?

#### Q08 — Camera movement
Tree at (750,450), camera at (200,100).
1. Find the initial screen position.
2. Move the camera right by 50. Where is the tree on screen?
3. Now move the camera up by 75. Where is the tree on screen?
4. Did its world coordinates change?
5. Explain the direction of apparent motion.
6. Derive the screen displacement for a stationary point w when camera c moves right by a.

#### Q09 — Simultaneous movement
Player X changes from 500 to 540. Camera X changes from 100 to 115.
1. Find the initial screen X.
2. Find the new screen X.
3. Determine the apparent displacement.
4. What if both moved right by 40?
5. Derive the general displacement relationship.

### IV · Visibility

#### Q10 — Point tests
1. On an 800 × 600 screen classify each point as visible or invisible. Test (0,0), (1,1), (400,300), (799,599), (800,599), (799,600), (800,600), (−1,300), (300,−1), (−100,−100).

#### Q11 — Intervals
1. Define a half-open interval.
2. Explain the lower bound on pixel coordinates.
3. Explain the upper bound.
4. Define an off-by-one error.
5. Are x < width and x <= width - 1 equivalent for integer x and positive integer width?

#### Q12 — C implementation
1. Implement `bool is_visible(Point screen, int width, int height)`.
2. Would checking only the upper-left point of a 100 × 100 building suffice? Explain.

### V · Following a player

#### Q13 — Centering
World 10000 × 6000, screen 800 × 600, player (5000,3000).
1. Find the desired centered screen position.
2. Find the required camera position.
3. Solve the transformation for camera position.
4. Generalize centering to arbitrary screen sizes.

#### Q14 — Movement
Use Q13 dimensions. Player moves from (5000,3000) to (5050,3025).
1. Find the new centered camera position.
2. Find the camera displacement.
3. Find the apparent player displacement.
4. Is the previous player position required?

#### Q15 — C implementation
1. Implement `Camera follow_player(Point player, int screen_width, int screen_height)` without boundaries. Keep this exercise separate from Q26.

### VI · Constraints

#### Q16 — Left boundary
World width 10000, screen width 800, player X 100. Assume centering before applying constraints.
1. Find desired camera X.
2. Which world X aligns with the first column?
3. Which aligns with the last column?
4. How many columns are outside the map?
5. How many are inside?
6. What minimum camera X prevents showing space left of the map?

#### Q17 — Right boundary
World width 4000, screen width 800.
1. Last valid world X?
2. Last valid screen X?
3. Maximum allowed camera X?
4. Derive a general expression.
5. Why does screen width matter?
6. Explain the role of subtracting one from each last index.
7. Is the maximum itself allowed?

#### Q18 — Two axes
World 4000 × 3000, screen 800 × 600, player (3900,2900).
1. Find the minimum camera position.
2. Find the maximum camera position.
3. Find the requested centered position.
4. Find the constrained position.
5. Where does the player appear?

### VII · Clamping

#### Q19 — Definition
1. Define clamping.
2. Which problem does it solve?
3. What precondition relates the two bounds?
4. Can both be negative?
5. Can the two be equal?

#### Q20 — Evaluation
1. Evaluate each (value, minimum, maximum), flagging invalid inputs. Use (−100,0,500), (0,0,500), (250,0,500), (500,0,500), (501,0,500), (−100,−50,50), (−25,−50,50), (100,20,20), (50,100,0).

#### Q21 — C implementation
1. Implement `int clamp(int value, int minimum, int maximum)` assuming valid bounds.

### VIII · Negative coordinates

#### Q22 — Camera outside the map
Compare a 400-pixel-tall map in a 600-pixel-tall screen at camera Y 0 and −100. Sketch the aligned rows if requested.
1. How can a camera have negative coordinates?
2. Does that alone imply an invalid memory access?
3. Why does negative camera Y shift the map down?
4. What happens with camera Y +100?
5. Can a stationary camera have a nonzero position?

#### Q23 — Smaller world
World 600 × 200, screen 1000 × 800.
1. Find unused horizontal space.
2. Find unused vertical space.
3. Compute all four margins for centering.
4. Where should the camera be?
5. Where does (0,0) appear?
6. Where does (300,100) appear?
7. Derive a centering equation for either axis.

#### Q24 — Mixed dimensions
World 5000 × 400, screen 800 × 600, player (2500,150).
1. Should the camera follow horizontally?
2. Should it follow vertically?
3. Compute the camera position.
4. Compute the player screen position.
5. Explain why each axis needs separate evaluation.

### IX · Integration

#### Q25 — Generalized axis
1. Implement `int calculate_camera_axis(int player_position, int screen_size, int world_size)` for larger, equal and smaller worlds. Follow within bounds when possible and center a smaller world.
2. Can two branches cover all three cases? Justify the equality case.

#### Q26 — Complete camera
1. Use Q25 to implement `Camera follow_player(Point player, int screen_width, int screen_height, int world_width, int world_height)`. Replace or rename Q15 if combining examples in C.

#### Q27 — Rendering sequence
Player (1750,1200), tree (1900,1300), farmhouse (1200,800). World 4000 × 3000, screen 800 × 600. All three objects are points.
1. Compute the constrained camera position.
2. Find the player screen position.
3. Find the tree screen position.
4. Find the farmhouse screen position.
5. Which points are visible?
6. Write C to render visible points using your functions and an assumed `void draw_pixel(int x, int y)`.

### X · Transfer

#### Q28 — Offset framing
Place the player one-third across the screen and halfway down, when possible.
1. Give a gameplay reason for this placement.
2. Modify the camera equations.
3. Do the world constraints change?

#### Q29 — Relative motion
The character moves 10 units right and the camera moves 15 units right.
1. Which direction does the character appear to move?
2. How far?
3. Generalize when rightward world motion appears leftward.

#### Q30 — Partial visibility
Building top left (−50,100) in screen space, size 100 × 100, screen 800 × 600.
1. Is the reference point visible?
2. Is any portion visible?
3. How many columns of the building are visible?
4. What limitation does this expose in is_visible?
5. What extra information would a rectangle visibility test require?

---

## Appendix B — Phase II, Chapter 5 • From array indices to a farm

G1–G5 are retrieval material. The 2D array below illustrates one design and leaves G6 open. For the original exercises assume a 10 × 10 farm, 32 × 32 tiles, no gaps, upper-left anchors, positive X right and Y down. The grid starts at world (0,0), camera (0,0), one world unit per pixel.

```c
#define MAP_WIDTH 10
#define MAP_HEIGHT 10
typedef enum { GRASS, DIRT, WATER, STONE, TILLED_SOIL } TerrainType;
typedef struct { TerrainType terrain; } Tile;
Tile map[MAP_HEIGHT][MAP_WIDTH];
```

### G1 • Find the pattern
1. Show the table and ask the learner to complete the missing world positions.

| Grid (column,row) | World (x,y) |
|---|---|
| (0,0) | (0,0) |
| (1,0) | (32,0) |
| (2,0) | (64,0) |
| (0,1) | (0,32) |
| (1,1) | ? |
| (3,2) | ? |
| (5,7) | ? |
| (9,9) | ? |

2. Which operation relates each grid component to its world component?
3. Generalize to rectangular tiles with independent widths and heights.
4. Which point of which tile does map[2][3] identify? Check using 48 × 16 tiles.
5. Implement Point grid_to_world(Point cell, int tile_width, int tile_height).

### G2 • Reverse the operation
1. Which columns contain world X values 0, 31, 32, 33, 319 and 320? Which are outside the farm?
2. Which cell would X = −1 belong to on an unbounded grid? Compare C integer division with mathematical floor.
3. How could you reject out-of-map input before indexing the array?
4. Implement and test a checked world-to-cell conversion.

### G3 • Draw the field
1. Derive loop bounds and row/column order for a rectangular map. Test 5 columns × 3 rows.
2. With an 800 × 600 window, predict where the small map appears for a fixed camera at zero and for a centered camera.
3. Historical raylib exercise, already covered. For transfer use the SDL3 port. Draw two colors, verify the last row and column, then expand to 100 × 100. Keep graphics calls separate from coordinate conversions.

### G4 • Visible tiles
1. Which columns intersect a view starting at world X 17 and spanning 80 pixels? Use 32-pixel tiles.
2. Repeat with a right boundary exactly on a tile edge. Derive an exclusive loop end.
3. Clip to the map, including centered negative cameras. Compare with drawing all cells.

### G5 • Mouse picking
1. Given camera (40,25) and mouse (63,39), identify the selected tile. State the units at each step.
2. Move the camera while keeping the cursor fixed. Predict the selection, then test.
3. Highlight the selected tile only when inside the map. Test the last pixel of each edge.

### G6 • First gameplay action

**G6 design.** For the live 100 × 100 farm, which layout would you choose for the first tillable map, and why? Compare a 2D array, a flat array and separate property arrays. Then use G6.1–G6.3 below.

1. **G6.1 · Specify.** Which terrain transitions should the hoe permit? Specify behavior for water, grass and already tilled soil.
2. **G6.2 · Implement.** Make one click change one valid tile. Preserve all other cells.
3. **G6.3 · Verify.** Test with a stationary camera, a moved camera and an outside click. Record results and unresolved issues in the session checkpoint.
