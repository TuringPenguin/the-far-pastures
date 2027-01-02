# The Far Pastures · Engineering jumping-off points

Pick a question you actually have. Make a prediction, follow one reference and look for a result that would change your mind. Stop when you can make the decision.

| When you notice… | Start here |
|---|---|
| The player reaches a pond corner or seems to jump | [Contact and elapsed time](#pond-contact-and-elapsed-time) |
| A click selects the wrong tile | [Coordinate spaces](#coordinate-spaces-and-inverse-functions) |
| Speed changes with frame rate | [Fractional motion](#quantization-boundaries) |
| A green test feels unconvincing | [Agents and evidence](#agents-and-evidence) |
| A small change touches too many files | [Architecture](#what-would-a-scripted-camera-change) |
| Two tiles seem to change together | [Copies and aliases](#value-semantics-and-aliasing) |
| A day or frame gets expensive | [Memory](#row-major-ordering) · [Rendering](#viewport-culling) · [Algorithms](#counting-watered-plots) |
| A function disappears from a binary | [Linking](#trace-a-harvest-through-the-linker) |
| A save, route or background job needs a design | [Later design questions](#later-design-questions) |

For the current call path, open the [code map](docs/code-map.md). For a deliberate exercise, use the [curriculum](FarPastures-Curriculum.md#technical-exercises). For an example you can run and adapt, search the [TIL collection](til/README.md).

## Movement and interaction

### Pond contact and elapsed time

**Would a missed collision necessarily mean the overlap test is wrong?** Sketch the player's path across one obstacle. Mark the start, the end and the first instant of contact. Distinguish crossing an entire obstacle from cutting across a corner.

The [player position](src/player/player.h) marks the bottom center of the feet. The 20 × 28 px placeholder describes the drawing. Which part should stop at the water is an open gameplay decision.

- **Geometry.** At rest, compare touching edges, a one-pixel overlap and a shared corner. For positive-area overlap, each axis must share a positive length. Decide separately whether touching should prevent movement parallel to the bank. See [MDN on collision detection](https://developer.mozilla.org/en-US/docs/Games/Techniques/2D_collision_detection).
- **Time.** Compare the [spawn speed](src/main.c), [step cap](src/camera/camera_timing.c) and [tile width](src/meadow_view.h). Predict the longest straight step in pixels. Could it skip a full tile head-on? What if a future dash quadrupled the speed?
- **Input.** If considering fixed ticks, trace one press through a frame with zero ticks and the next with two. Where should the press wait, and what consumes it? Read the accumulator section of [Fix Your Timestep!](https://gafferongames.com/post/fix_your_timestep/).

### Coordinate spaces and inverse functions

Trace a click at logical field pixel (63, 39) with camera origin (40, 25). Adding the origin gives world pixel (103, 64). With 32 px tiles that lands exactly at the top of row 2, column 3. Adjacent rows occupy [32, 64) and [64, 96). [Dijkstra on zero-based indexing](https://www.cs.utexas.edu/~EWD/transcriptions/EWD08xx/EWD831.html) explains why these boundaries compose neatly.

**Where does the inverse stop working?** Subtracting the same camera origin recovers the screen point. Converting the tile back gives only its top-left world pixel. Try the [negative-edge TIL](til/grid-picking.md) for a failure that appears before division.

**Add zoom on paper.** Given `screen = (world − camera) × zoom`, derive the inverse for a positive zoom. Try camera (10, 20), world point (30, 50) and zoom 2, then a fractional zoom with pixel rounding. Compare [Godot's matrix explanation](https://docs.godotengine.org/en/stable/tutorials/math/matrices_and_transforms.html) with [raylib's camera example](https://github.com/raysan5/raylib/blob/master/examples/core/core_2d_camera.c).

### Quantization boundaries

Use a hypothetical speed of 240 px/s to make the error visible. At 144 updates per second, each ideal step is 5/3 px.

| What survives each update | First three displayed positions | After one second |
|---|---|---|
| Truncated step | 1, 2, 3 | 144 px |
| Rounded step | 2, 4, 6 | 288 px |
| Fractional position rounded only for display | 2, 3, 5 | 240 px |

In [the player code](src/player/player.c), `player->x` retains fractional pixels. [Camera follow](src/camera/camera_movement.c) preserves that precision within the field limits. Each frame, [`meadow_view()`](src/meadow_view.c) uses `roundf()` to produce a whole-pixel camera position shared by drawing, culling, and mouse picking. If drawing rounds 31.8 to 32 while picking truncates it to 31, the leftmost screen pixel shows column 1 but selects column 0. Sharing the conversion keeps those decisions consistent.

**Try it elsewhere.** For 10 ms simulation ticks and a sequence of 16 ms frames, what happens if every frame discards its remainder? Compare [integer movement with a remainder](https://www.maddymakesgames.com/articles/celeste_and_towerfall_physics/index.html) with [pixel snapping](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/U2D.PixelPerfectRendering.html). If the concern is precision, [Goldberg on rounding error](https://docs.oracle.com/cd/E19957-01/806-3568/ncg_goldberg.html) helps distinguish representation error from repeatedly discarding fractions.

## Supervision and architecture

### Agents and evidence

| Question | Small investigation |
|---|---|
| Did the assignment leave a policy implicit? | Read [MIT's agentic coding notes](https://missing.csail.mit.edu/2026/agentic-coding/) beside the [movement handoff](PROGRESS.md#ready-for-delegation). Which observations could a reviewer reproduce without asking the author? |
| Can the test share the bug? | Read [QuickCheck](https://www.cs.tufts.edu/~nr/cs257/archive/john-hughes/quick.pdf) on properties. Test [visible_tiles](src/world/grid.c) by scanning for positive interval overlap instead of repeating its division. Keep the smallest disagreement. |
| What can a clean sanitizer run miss? | In a disposable fixture, compare an out-of-bounds access with an incorrect stride that lands inside the array. Predict which requires a [whole-state comparison](til/batch-transitions.md). See [AddressSanitizer](https://clang.llvm.org/docs/AddressSanitizer.html) and [UndefinedBehaviorSanitizer](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html). |
| Can an old example shorten a new assignment? | Try the [spreadsheet handoff](til/README.md#reuse-in-another-project) from two existing examples. Identify one assumption that changes before giving them to an agent. |

### What would a scripted camera change?

Read [Parnas on decomposing systems into modules](https://john.cs.olemiss.edu/~hcc/csci555/notes/localcopy/Parnas_Criteria_Decomposing.pdf) with one change in mind. A cutscene should follow a point other than the player while respecting the same map edges.

Trace [follow_player and follow_axis](src/camera/camera_movement.c). Which part knows the target, which knows the bounds, and which should know about the cutscene? Compare passing the whole game, passing a player and passing a target position. Sketch the smallest change and name a [camera test](tests/camera_movement.c) that should still pass.

## Memory and performance

### Value semantics and aliasing

Compare `Tile copy = map[i]` and `Tile *alias = &map[i]` against the [current layout](src/world/terrain.h). Predict which changes the original crop when you update its growth days. Then suppose the crop becomes a pointer. Which values would a struct assignment copy, and who would own the pointed-to crop?

A read-only access path through `const Tile *` still permits a separate writable alias to change a mutable tile. See [C objects and effective types](https://en.cppreference.com/w/c/language/object.html).

### Memory alignment and padding

Predict the offsets in a struct with members `char, int, char` and again with `int, char, char`. With 4-byte integers and 4-byte integer alignment, common sizes are 12 and 8 bytes. A 4-byte difference costs 40,000 bytes across 10,000 elements.

Measure `sizeof(Tile)`, `_Alignof(Tile)` and `offsetof(Tile, crop)` on the actual type before drawing conclusions. Which field would you move, and what measured problem would that solve?

### Row-major ordering

The [daily update](src/world/terrain.c) scans a flat array. For a 100-column field, successive columns are one tile apart and successive rows are 100 tiles apart. With hypothetical 8-byte tiles, the respective strides are 8 and 800 bytes. Both traversals visit 10,000 tiles.

1. Predict how many adjacent tiles fit on an aligned 64-byte cache line using the hypothetical layout. Substitute the measured tile size. See [Cornell on caches](https://www.cs.cornell.edu/courses/cs3410/2025sp/notes/caches.html) and [Beej on arrays](https://beej.us/guide/bgc/html/split/arrays.html).
2. Compare a read-only checksum in both orders on several working sets. Keep setup and printing outside the timed region. Reject the comparison if the checksums differ.
3. If the result surprises you, check [compiler vectorization](https://llvm.org/docs/Vectorizers.html) and the paging and translation cache chapters of [OSTEP](https://pages.cs.wisc.edu/~remzi/OSTEP/). What experiment could separate a compiler effect from a memory effect?

### Viewport culling

The [logical view](src/meadow_view.h) reserves 56 of 600 px for the toolbar. At the origin the 800 × 544 px field covers 25 × 17 tiles, or **425 cells**. Shift the camera one pixel on each axis well inside the map and the count rises to 26 × 18, or **468 cells**. Which strips became visible?

For a counterexample to corner tests, place a building across the entire viewport with its left and right sides offscreen. Intersect each axis using the larger start and smaller end. Compare the result with [visible_tiles](src/world/grid.c) and [MDN on scrolling tilemaps](https://developer.mozilla.org/en-US/docs/Games/Techniques/Tilemaps/Square_tilemaps_implementation:_Scrolling_maps).

**What actually gets drawn?** Count visible cells, calls from [draw_meadow](src/main.c) and backend submissions separately. Trace a rectangle through [SDL's renderer](https://github.com/libsdl-org/SDL/blob/main/src/render/SDL_render.c) at the installed version. For a historical comparison, look for `rlDrawRenderBatch` in [raylib](https://github.com/raysan5/raylib/blob/master/src/rlgl.h).

### Counting watered plots

Let n be the number of tiles and k the number watered. What exactly does the caller want?

| Representation | Count | Find all watered tiles | Risk |
|---|---|---|---|
| Scan the field | O(n) | O(n) | Repeated scans |
| Keep a count | O(1) | O(n) | A missed transition makes the count stale |
| Keep a dense list of watered indices with a length | O(1) | O(k) | Duplicate entries and removal cost |

Use the scan as an independent check after repeated watering, harvesting and a day change. Determine whether query frequency justifies extra state. Read [OpenDSA on time and space](https://opendsa-server.cs.vt.edu/ODSA/StandaloneModules/20221129164143/html/AnalSpace.html).

For nearby animals, compare a uniform grid with a full scan. What happens to query and membership costs when the whole herd moves into one pen?

## Build and platform reference

### Trace a harvest through the linker

For Chapter 10, pick any unfamiliar step. The [game](src/main.c) and [farming test](tests/farming.c) both call `harvest_carrot`. Its [header](src/world/farming.h) declares the function. Its [source file](src/world/farming.c) defines it. [CMake](CMakeLists.txt) compiles the core once per build configuration and links the needed objects into each executable.

**Where does the call get resolved?** From the project root on macOS, predict which commands below will show a declaration, an unresolved reference or a definition.

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target test_farming
cc -std=c17 -Isrc -E tests/farming.c | grep harvest_carrot
cc -std=c17 -Isrc -c tests/farming.c -o build/inspect-farming.o
nm build/inspect-farming.o | grep harvest_carrot
ar -t build/libfar_pastures_core.a
nm -g build/libfar_pastures_core.a | grep harvest_carrot
nm build/test_farming | grep harvest_carrot
otool -L build/test_farming
```

The preprocessor expands the includes and leaves the declaration and calls in one translation unit. In the test object, `U _harvest_carrot` means compilation succeeded with a reference for the linker to resolve. Look for `T _harvest_carrot` in the archive and linked test in a normal unstripped build. The executable contains its own linked code. `otool -L` lists dynamic dependencies, so neither the static archive nor SDL should appear for this test.

**Which helpers need a public name?** [`advance_tile_day`](src/world/terrain.c) is private to one source file. Callers advance the field through `advance_field_day`. [`tile_index`](src/world/terrain.h) is a small `static inline` definition shared through a header. Each including translation unit gets its own internal definition. The compiler can still emit a call. Compare `nm` with `nm -g` on the archive to see which names are external.

**What rebuilds?** After the next change to a rule in `farming.c`, try `cmake --build build --target test_farming --verbose`. Expect the implementation to recompile and the test to relink. Changing `farming.h` can also recompile its consumers.

**Where did the symbol go?** In an earlier headless build with Apple Clang 21, `-DCMAKE_BUILD_TYPE=Release` and `-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON`, all seven tests passed even though `nm` no longer listed `harvest_carrot` in `test_farming`. Link-time optimization can inline a call across source files and eliminate a standalone function. Compare the disassembly before concluding which optimization occurred.

### SDL and CMake by task

Use the documentation matching your installed headers. The migration IDs refer to the [SDL3 case study](FarPastures-Curriculum.md#sdl3-migration).

| When | Read just enough to… | Bring back to the project |
|---|---|---|
| M0 and M4 | Compare the macOS columns in [SDL high DPI](https://wiki.libsdl.org/SDL3/README-highdpi), then examine [logical presentation](https://wiki.libsdl.org/SDL3/SDL_SetRenderLogicalPresentation), [window-to-render coordinates](https://wiki.libsdl.org/SDL3/SDL_RenderCoordinatesFromWindow) and [event conversion](https://wiki.libsdl.org/SDL3/SDL_ConvertEventToRenderCoordinates). | Label window, output, logical, world and tile units on a sketch. Predict a 2× boundary and a point in a margin. Convert a sample or an event once. |
| M1 and M2 | Locate the imported target in [SDL's CMake introduction](https://wiki.libsdl.org/SDL3/INTRO-cmake), the entry point in [main functions](https://wiki.libsdl.org/SDL3/README-main-functions) and the return contract for [window and renderer creation](https://wiki.libsdl.org/SDL3/SDL_CreateWindowAndRenderer). | Review a generated build change against the [Homebrew formula](https://formulae.brew.sh/formula/sdl3). Trace one failed startup. |
| M3–M5 | Compare [polling](https://wiki.libsdl.org/SDL3/SDL_PollEvent) with [keyboard state](https://wiki.libsdl.org/SDL3/SDL_GetKeyboardState) and [mouse state](https://wiki.libsdl.org/SDL3/SDL_GetMouseState). Check [timer units](https://wiki.libsdl.org/SDL3/SDL_GetTicksNS) and [vsync](https://wiki.libsdl.org/SDL3/SDL_SetRenderVSync). | Explain how a quick press could be missed by a snapshot and why refresh rate cannot determine simulated time. |
| M6–M7 | [Fractional motion](#quantization-boundaries) and the [SDL 2D renderer](https://wiki.libsdl.org/SDL3/CategoryRender) | Trace a position from world state to a pixel. Identify the main-thread work. |
| M8–M9 | Check [CTest registration](https://cmake.org/cmake/help/latest/command/add_test.html) and [execution](https://cmake.org/cmake/help/latest/manual/ctest.1.html). Read the [work order](FarPastures-Curriculum.md#a-first-work-order). | Show a test has been discovered, can fail for the intended reason and exercises the production logic. |

## Later design questions

| Trigger | Source and focus | Investigation |
|---|---|---|
| A save is interrupted | [Atomic Commit in SQLite](https://sqlite.org/atomiccommit.html), sections on assumptions and simulated power loss | Sketch a failure timeline for the game's file format. Identify which guarantees need OS support. This is a case study, with no database dependency implied. |
| The first robot takes an expensive route | [Red Blob Games on A*](https://www.redblobgames.com/pathfinding/a-star/introduction.html), frontier and cost-so-far diagrams | Construct a map where BFS minimizes steps but consumes more battery. Run Dijkstra on the same map with energy as the edge weight. |
| A background job is proposed | [OSTEP](https://pages.cs.wisc.edu/~remzi/OSTEP/) on locks and condition variables and [ThreadSanitizer](https://clang.llvm.org/docs/ThreadSanitizer.html) | Draw happens-before edges for publishing a finished map. Look for one race and one logically stale yet synchronized result. |
| Two planets report events at the same time | Lamport, [Time, Clocks, and the Ordering of Events in a Distributed System](https://lamport.azurewebsites.net/pubs/time-clocks.pdf) | Distinguish causal order from a chosen tie-break. Explain why a local game can usually use one tick and a sequence number. |
