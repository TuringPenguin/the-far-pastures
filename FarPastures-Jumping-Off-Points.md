# The Far Pastures — Engineering Jumping-Off Points

Use this companion to the [curriculum](FarPastures-Curriculum.md) when a design choice or defect calls for deeper study. Start with [essential references by task](#essential-references-by-task) for the current slice. Explore [optional investigations](#optional-investigations) when a measurement, failure or question makes them useful.

For a short optional read, try Dijkstra on [why numbering should start at zero](https://www.cs.utexas.edu/~EWD/transcriptions/EWD08xx/EWD831.html). For a deeper study of systems design, start with [software architecture](#5-software-architecture) and the Parnas paper.

| Topic | A question from the farm |
|---|---|
| [1. Mathematics](#1-mathematics) | How does a mouse position become a tile selection? |
| [2. Computer architecture](#2-computer-architecture) | Why can two loops that visit the same tiles take different amounts of time? |
| [3. Game engines](#3-game-engines) | How much work does the renderer actually do? |
| [4. Computational geometry](#4-computational-geometry) | Can a building be visible when all four corners are offscreen? |
| [5. Software architecture](#5-software-architecture) | What should change when the camera follows a different target? |
| [6. Systems programming](#6-systems-programming) | When do two variables refer to the same tile? |
| [7. Algorithms](#7-algorithms) | What gets slower as the farm grows? |
| [8. Quantization boundaries](#8-quantization-boundaries) | Why can rounding cost the camera 96 pixels in one second? |
| [Putting it together](#putting-it-together) | What happens when the player waters a crop? |

The [SDL3 game](src/main.c) draws a checkerboard, culls offscreen tiles, and highlights the tile under the cursor as the camera pans. The other snippets illustrate exercises and possible designs. Types such as `Point` and `Tile` come from the lessons.

## Essential references by task

Read just the portion that answers the current decision. Each row ends in a prediction, diagram or test. Use the SDL3 reference matching the installed headers. The raylib examples below are historical comparisons for the working prototype.

| When | Read just enough to… | Bring back to the project |
|---|---|---|
| M0 and M4 | Compare the macOS columns in [SDL high DPI](https://wiki.libsdl.org/SDL3/README-highdpi), then examine [logical presentation](https://wiki.libsdl.org/SDL3/SDL_SetRenderLogicalPresentation), [window-to-render coordinates](https://wiki.libsdl.org/SDL3/SDL_RenderCoordinatesFromWindow) and [event conversion](https://wiki.libsdl.org/SDL3/SDL_ConvertEventToRenderCoordinates). | Label window, output, logical, world and tile units on a sketch. Predict a 2× boundary and a point in a margin. Convert a sample or an event once. |
| M1 and M2 | Locate the imported target in [SDL's CMake introduction](https://wiki.libsdl.org/SDL3/INTRO-cmake), the entry point in [main functions](https://wiki.libsdl.org/SDL3/README-main-functions) and the return contract for [window and renderer creation](https://wiki.libsdl.org/SDL3/SDL_CreateWindowAndRenderer). | Review a generated build change against the [Homebrew formula](https://formulae.brew.sh/formula/sdl3). Trace one failed startup. |
| M3–M5 | Compare [polling](https://wiki.libsdl.org/SDL3/SDL_PollEvent) with [keyboard state](https://wiki.libsdl.org/SDL3/SDL_GetKeyboardState) and [mouse state](https://wiki.libsdl.org/SDL3/SDL_GetMouseState). Check [timer units](https://wiki.libsdl.org/SDL3/SDL_GetTicksNS) and [vsync](https://wiki.libsdl.org/SDL3/SDL_SetRenderVSync). | Explain how a quick press could be missed by a snapshot and why refresh rate cannot determine simulated time. |
| M6–M7 | Review [quantization](#8-quantization-boundaries) and the [SDL 2D renderer overview](https://wiki.libsdl.org/SDL3/CategoryRender). | Trace the camera from fractional state to a pixel and explain which work stays on the main thread. |
| M8–M9 | Check [CTest registration](https://cmake.org/cmake/help/latest/command/add_test.html) and [execution](https://cmake.org/cmake/help/latest/manual/ctest.1.html). Read the [work order](FarPastures-Curriculum.md#a-first-work-order). | Show a test has been discovered, can fail for the intended reason and exercises the production logic. |
| G6 | Review [row-major layout](#row-major-ordering), [aliasing](#value-semantics-and-aliasing) and [padding](#memory-alignment-and-padding). | Estimate storage for 10,000 cells, then measure. Identify the owner and the cost of scanning just one field. |
| First Harvest | Study [overlap](#4-computational-geometry) and the accumulator in [Fix Your Timestep!](https://gafferongames.com/post/fix_your_timestep/). | Draw one frame with no tick and one with two. Explain why one button press must survive the first and fire only once in the second. |

## Optional investigations

Use one question when it becomes useful. The original eight essays below are worked examples. Their further reading and experiments remain optional.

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

**Where did the symbol go?** In a separate headless build with Apple Clang 21, `-DCMAKE_BUILD_TYPE=Release` and `-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON`, all seven tests passed even though `nm` no longer listed `harvest_carrot` in `test_farming`. Link-time optimization can inline a call across source files and eliminate a standalone function. Compare the disassembly before concluding which optimization occurred.

### Agents and evidence

- **What belongs in a task description?** Read [MIT Missing Semester on agentic coding](https://missing.csail.mit.edu/2026/agentic-coding/) alongside [AGENTS.md](AGENTS.md). Give a reviewer the smallest context that still reveals the scale policy. Compare the first failure with one from a task that specified only “port the input.” Record review and repair effort.
- **Can the test be wrong in the same way as the code?** Read Claessen and Hughes, [QuickCheck](https://www.cs.tufts.edu/~nr/cs257/archive/john-hughes/quick.pdf), on properties and generators. Implement a bounded C loop over camera and tile sizes. Compare a scan based on interval overlap with the division-based culler. Save a minimal disagreement. No framework is required.
- **What does a green memory check cover?** Follow the diagnostic examples for [AddressSanitizer](https://clang.llvm.org/docs/AddressSanitizer.html) and [UndefinedBehaviorSanitizer](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html). In an isolated fixture, distinguish an invalid access from a wrong but in-bounds row stride. Predict which needs a behavioral oracle.

### Systems, algorithms and performance

| Trigger | Source and focus | Investigation |
|---|---|---|
| A tile scan becomes expensive | [Operating Systems: Three Easy Pieces](https://pages.cs.wisc.edu/~remzi/OSTEP/), chapters on the memory API, paging and translation caches, then [LLVM vectorizers](https://llvm.org/docs/Vectorizers.html) on optimization remarks | Vary stride and working set. Check compiler output and checksum before blaming the cache. |
| Many submissions per frame | [SDL rendering source](https://github.com/libsdl-org/SDL/blob/main/src/render/SDL_render.c), at the tag matching the build for exact behavior | Follow a filled rectangle through queuing and submission. Separate visible cells, library calls and actual backend work. |
| A save is interrupted | [Atomic Commit in SQLite](https://sqlite.org/atomiccommit.html), sections on assumptions and simulated power loss | Sketch a failure timeline for the game's file format. Identify which guarantees need OS support. This is a case study, with no database dependency implied. |
| The first robot takes an expensive route | [Red Blob Games on A*](https://www.redblobgames.com/pathfinding/a-star/introduction.html), frontier and cost-so-far diagrams | Construct a map where BFS minimizes steps but consumes more battery. Run Dijkstra on the same map with energy as the edge weight. |
| A background job is proposed | [OSTEP](https://pages.cs.wisc.edu/~remzi/OSTEP/) on locks and condition variables and [ThreadSanitizer](https://clang.llvm.org/docs/ThreadSanitizer.html) | Draw happens-before edges for publishing a finished map. Look for one race and one logically stale yet synchronized result. |
| Two planets report events at the same time | Lamport, [Time, Clocks, and the Ordering of Events in a Distributed System](https://lamport.azurewebsites.net/pubs/time-clocks.pdf) | Distinguish causal order from a chosen tie-break. Explain why a local game can usually use one tick and a sequence number. |

## 1. Mathematics

### Coordinate spaces and inverse functions

A coordinate pair needs a reference frame and units. Our camera origin is the world position that appears at the upper-left of the screen. With no rotation or zoom, moving the camera 40 pixels right shifts a stationary object's screen position 40 pixels left.

| Conversion | Operation on one axis |
|---|---|
| Grid to world | `world_x = column * tile_width` |
| World to screen | `screen_x = world_x - camera_x` |
| Screen to world | `world_x = screen_x + camera_x` |
| World to grid | `column = world_x / tile_width` for valid nonnegative pixels |

The two camera conversions are inverses as long as the camera stays fixed and arithmetic is exact. A world-to-screen-to-world round trip should recover the original point.

Tile selection discards information. With 32-pixel tiles, world position `(47, 85)` selects cell `(1, 2)`. Converting that cell back gives its upper-left corner, `(32, 64)`. Every pixel in the tile maps to that same cell.

One C detail matters here. Integer division truncates toward zero, so `-1 / 32` evaluates to `0`. For a finite map starting at the origin, reject out-of-bounds world coordinates before dividing. Otherwise a click just outside the farm can modify its first column.

### Affine transformations

An affine transformation combines a linear transformation with a translation. Scaling, rotation, reflection, and translation are all examples. Consider zooming by a positive factor `z` around the camera's upper-left corner.

```c
screen.x = (world.x - camera.x) * z;
screen.y = (world.y - camera.y) * z;
```

The same operation can be expressed using homogeneous coordinates. The extra component lets a single matrix represent scaling and translation together.

$$
\begin{bmatrix}s_x\\s_y\\1\end{bmatrix}
=
\begin{bmatrix}
z & 0 & -zc_x\\
0 & z & -zc_y\\
0 & 0 & 1
\end{bmatrix}
\begin{bmatrix}w_x\\w_y\\1\end{bmatrix}
$$

**Try it.** Derive the inverse of the zoomed transformation. Test it with a camera at `(10, 20)`, a world point at `(30, 50)`, and a zoom factor of 2. Predict what happens if you round to whole pixels before reversing the transformation.

**Where it transfers.** Robotics, geographic information systems, computer vision, image processing, and computer-aided design all require conversions between reference frames.

**Read further.** [Godot — Matrices and transforms](https://docs.godotengine.org/en/stable/tutorials/math/matrices_and_transforms.html) and [raylib's 2D camera example](https://github.com/raysan5/raylib/blob/master/examples/core/core_2d_camera.c). Compare `camera.target` and `camera.offset` with the world point and desired screen position from our camera exercises.

## 2. Computer architecture

### Cache lines and spatial locality

A processor keeps recently used data in small, fast caches. When it fetches a value from memory, it typically brings in a contiguous block called a **cache line**. Nearby values can then be available when the program needs them. Accessing neighboring addresses close together in time is called **spatial locality**.

```text
Registers → L1 cache → L2 cache → further cache levels, if present → RAM
```

Imagine a machine with 64-byte cache lines and an array of 8-byte tiles starting on a line boundary. One line holds eight tiles. If you visit a row from left to right, you can use all eight before moving on.

### Row-major ordering

C stores `Tile map[100][100]` as an array of rows. Within each row the columns are consecutive. Compare these traversals.

```c
// A. Adjacent tiles in a row
for (int row = 0; row < 100; row++) {
    for (int col = 0; col < 100; col++) {
        process(map[row][col]);
    }
}

// B. The same column in consecutive rows
for (int col = 0; col < 100; col++) {
    for (int row = 0; row < 100; row++) {
        process(map[row][col]);
    }
}
```

For those hypothetical 8-byte tiles, A advances 8 bytes in its inner loop. B advances 800 bytes. Both visit 10,000 elements and have the same asymptotic complexity. Their memory access patterns can produce different running times. The actual difference depends on the hardware, compiler, working set, and what `process` does.

**Try it.** Sum the same terrain values in both orders. Check that the totals agree. Measure each traversal several times with increasingly large arrays, keeping printing and drawing outside the timed region.

**Where it transfers.** Database scans, numerical computing, machine learning, and scientific simulations.

**Read further.** [Cornell CS 3410 — Caches](https://www.cs.cornell.edu/courses/cs3410/2025sp/notes/caches.html) and [Beej's Guide to C Programming — Arrays](https://beej.us/guide/bgc/html/split/arrays.html), especially sections 6.5 and 6.6 on multidimensional arrays and pointers.

## 3. Game engines

### Viewport culling

Culling skips work for objects that cannot contribute to the current picture. Our 100 × 100 farm contains 10,000 tiles. With the camera at `(0, 0)`, the 800 × 600 viewport covers 25 columns and 19 rows of 32-pixel tiles. The last row contributes 24 visible pixels.

That gives 475 calls to `SDL_RenderFillRect` per frame, a 95.25% reduction from drawing all 10,000 tiles. Frame time also depends on other CPU and GPU work, so measure it separately.

The starting position matters. An 80-pixel-wide view can touch either three or four columns.

| Camera X | Visible pixels | Columns | Exclusive loop end |
|---|---|---|---|
| 16 | 16–95 | 0, 1, 2 | 3 |
| 17 | 17–96 | 0, 1, 2, 3 | 4 |

The `visible_tiles` helper in [src/world/grid.c](src/world/grid.c) first intersects the viewport with the map. For a nonempty interval it divides the last included pixel by the tile size, then adds one to get the exclusive loop end. This works for both axes and for a negative camera position.

### Sprite batching

Culling determines what to submit. **Batching** groups compatible rendering operations so the GPU can process them together. A call to `DrawRectangle` does not necessarily trigger a separate GPU draw call. Raylib's `rlgl` layer can collect geometry into batches. Texture changes, rendering state, and buffer capacity can affect how often it submits them.

### Spatial partitioning

A terrain grid lets us calculate which cells intersect a viewport directly. Moving objects present a different problem. Imagine finding nearby animals among 10,000 spread across a planet.

One design assigns animals to regions. A query checks the relevant regions and then tests individual candidates. Movement requires updating region membership. If all the animals gather in one pen, the benefit of that partition can shrink.

**Try it.** Compare a uniform grid, a spatial hash, and a quadtree for a sparse planet with a crowded village. Consider both query cost and the cost of keeping the data current.

**Read further.** [MDN — Scrolling tilemaps](https://developer.mozilla.org/en-US/docs/Games/Techniques/Tilemaps/Square_tilemaps_implementation:_Scrolling_maps), [MDN — Spatial data structures for collision detection](https://developer.mozilla.org/en-US/docs/Games/Techniques/2D_collision_detection), and [raylib's rendering implementation](https://github.com/raysan5/raylib/blob/master/src/rlgl.h). Search the last file for `rlDrawRenderBatch`.

## 4. Computational geometry

### Intervals and axis-aligned bounding boxes

A half-open interval includes its start and excludes its end. Adjacent tiles occupying `[0, 32)` and `[32, 64)` agree on the boundary. Pixel 32 belongs only to the second tile.

An **axis-aligned bounding box** (AABB) is a rectangle whose sides are parallel to the coordinate axes. For rectangles with positive width and height, positive-area overlap requires an intersection along both axes.

```c
bool overlap =
    a.left < b.right &&
    a.right > b.left &&
    a.top < b.bottom &&
    a.bottom > b.top;
```

Touching edges alone do not count under this convention. A 1,000-pixel-wide building starting at `(-100, 200)` can cross an 800-pixel-wide screen with all four corners outside. Checking interval overlap handles this case.

### Clipping

Culling can skip an invisible object entirely. Clipping limits the visible portion of an object that crosses a boundary. For two horizontal intervals, take the larger left edge and the smaller right edge.

```text
left  = max(a.left, b.left)
right = min(a.right, b.right)
width = max(0, right - left)
```

For a building spanning `[-50, 50)` and a viewport spanning `[0, 800)`, the visible interval is `[0, 50)`. If all 100 rows are visible, that gives 5,000 visible pixels.

| Gameplay question | Geometric operation |
|---|---|
| Is the cursor over a crop? | Point containment |
| Can a barn fit here? | Rectangle overlap |
| Is the building visible? | Rectangle intersection |
| Which part appears onscreen? | Clipping |
| Is a character within reach? | Distance comparison |

**Read further.** Start with [MDN — 2D collision detection](https://developer.mozilla.org/en-US/docs/Games/Techniques/2D_collision_detection). For rotated shapes, explore the separating axis theorem. For lines of sight, explore ray casting and line clipping.

## 5. Software architecture

### Information hiding and separation of concerns

The camera exercises separated three decisions. Each can change for a different reason.

| Function from the exercises | Decision it owns | A possible reason to change |
|---|---|---|
| `follow_player` | Where the player should appear onscreen | Give the player more room to see ahead |
| `constrain_camera_axis` | How the camera behaves at map boundaries | Align a small world to the top instead of centering it |
| `clamp` | How to restrict a number to an inclusive range | Change how invalid bounds are handled |

The caller of `constrain_camera_axis` supplies a desired position and two dimensions. It can use the result without duplicating the small-world centering rule. This is **information hiding**. A cinematic camera could share the same constraint function while calculating its own desired position.

### Cohesion and coupling

**Cohesion** describes how closely related a module's responsibilities are. A camera module that converts between spaces and follows a target has a clear purpose. Adding crop pricing and inventory saving gives it unrelated reasons to change.

**Coupling** describes the dependencies between components. Compare these proposed interfaces.

```c
void update_camera(Game *game);

Point follow_player(Point player,
                    int screen_width, int screen_height,
                    int world_width, int world_height);
```

| Consideration | Entire game state | Explicit parameters |
|---|---|---|
| Call site | Short | More arguments to keep in order |
| Dependencies | Inspect the function to discover them | Visible in the signature |
| Isolated testing | May require constructing game state | Supply a point and dimensions |
| Access to unrelated state | Potentially broad | Limited by the inputs |
| Adding a dependency | Can be invisible to callers | Requires an interface change |

A third option is to group related inputs into small types, such as a `Size` holding width and height. That reduces parameter count while keeping dependencies visible. Introduce it when the group has a consistent meaning across callers.

### A design test

Imagine simulating an entire growing season without opening a window. If crop growth depends directly on SDL or raylib drawing functions, that experiment becomes awkward. One possible arrangement is for input code to translate a click into a requested action, simulation code to decide whether it succeeds, and rendering code to display the resulting terrain.

**Try it.** Sketch the smallest change needed to switch from a player-following camera to a scripted camera. Identify which functions should remain untouched and what tests would protect their behavior.

**Read further.** David Parnas, [On the Criteria To Be Used in Decomposing Systems into Modules](https://john.cs.olemiss.edu/~hcc/csci555/notes/localcopy/Parnas_Criteria_Decomposing.pdf). Compare the two decompositions and pay attention to which design decisions each module hides.

## 6. Systems programming

### Value semantics and aliasing

A structure assignment copies the values of its members.

```c
Point a = {100, 200};
Point b = a;
b.x = 500;  // a.x is still 100
```

This makes it easy to calculate a screen position without accidentally moving an object in the world. A structure containing a pointer deserves extra thought. Copying the pointer member copies its address, so the two copies can still refer to shared data.

```c
Point *p = &a;
Point *q = &a;
q->x = 500;  // p->x and a.x now also read as 500
```

This is **aliasing**. The rendering exercise used `const Point *points` to prevent modification through that pointer. A different, writable pointer can still modify the underlying object. When sharing state, decide who owns it, who may change it, and how long it remains valid.

### Memory alignment and padding

C implementations can insert padding between members and at the end of a structure to meet alignment requirements. Consider two hypothetical tile layouts.

```c
typedef struct {
    char terrain;
    int moisture;
    char fertility;
} TileA;

typedef struct {
    int moisture;
    char terrain;
    char fertility;
} TileB;
```

On a system with four-byte integers aligned to four bytes, the following layouts are common.

```text
TileA   0 terrain | 1–3 padding | 4–7 moisture | 8 fertility | 9–11 padding
TileB   0–3 moisture | 4 terrain | 5 fertility | 6–7 padding
```

| Number of tiles | 12 bytes per tile | 8 bytes per tile |
|---:|---:|---:|
| 10,000 | 120 kB | 80 kB |
| 1,000,000 | 12 MB | 8 MB |
| 100,000,000 | 1.2 GB | 800 MB |

**Try it.** Use `sizeof(TileA)`, `_Alignof(TileA)`, and `offsetof(TileA, moisture)` from `<stddef.h>` to check the actual sizes and offsets on your machine. Repeat for `TileB`. Consider the memory saved at your expected map size before sacrificing readability for packing.

**Read further.** [C reference — Objects, effective type, and alignment](https://en.cppreference.com/w/c/language/object.html) and [Beej's Guide — Arrays and pointers](https://beej.us/guide/bgc/html/split/arrays.html).

## 7. Algorithms

### Asymptotic complexity

Big O describes how a resource requirement grows with input size. Specify which quantity grows. For a map, `n` might mean the number of tiles, the number of crops, or the number of objects in view.

| Growth | Example |
|---|---|
| O(1) | Read one tile by valid array indices |
| O(log n) | Binary search a sorted inventory |
| O(n) | Update every crop once |
| O(n log n) | Sort an inventory with merge sort |
| O(n²) | Compare every pair of animals |
| O(2ⁿ) | Visit every subset of n items with constant work per subset |

| n | n log₂ n, approximately | n² |
|---:|---:|---:|
| 10 | 33 | 100 |
| 100 | 664 | 10,000 |
| 1,000 | 9,966 | 1,000,000 |
| 10,000 | 132,877 | 100,000,000 |

These values illustrate growth. Actual running time depends on the work per step, memory access, and hardware.

The original full-map traversal visited `W × H` tiles. The visible-range loop visits `V` visible tiles. With a fixed viewport, tile dimensions, and zoom, `V` has an upper bound independent of map size. Camera alignment can still change the exact count.

### Time–space tradeoffs

Suppose the player wants to know how many crops are watered. Let `n` be the total number of crops and `k` the number currently watered.

| Design | Query cost | Extra storage | Maintenance |
|---|---|---|---|
| Scan every crop | O(n) to count | O(1) | Read current state |
| Maintain a counter | O(1) to count | O(1) | Update on every wet/dry transition |
| Maintain a set of watered crops | O(k) to visit the watered crops | O(k) | Keep membership accurate as crops change |

A counter speeds up counting but gives no locations. A set can help when the game needs to operate on watered crops individually. Both introduce bookkeeping. Rain, drying, harvesting, and loading a save are all places where the derived state could drift.

**Try it.** Implement the scan as a reference check before trying a counter. After a sequence of state changes, compare the two results. Measure how often the game actually needs the answer.

**Read further.** [OpenDSA — Space bounds and time–space tradeoffs](https://opendsa-server.cs.vt.edu/ODSA/StandaloneModules/20221129164143/html/AnalSpace.html).

## 8. Quantization boundaries

At 240 pixels per second and 144 frames per second, the camera travels exactly 5/3 pixels per frame in ideal arithmetic. How far does it travel in one second if every frame has to land on a whole pixel?

| What the next frame inherits | First three displayed X positions from zero | X after one second |
|---|---|---|
| Add the displacement truncated to 1 pixel | 1, 2, 3 | 144 px |
| Add the displacement rounded to 2 pixels | 2, 4, 6 | 288 px |
| Accumulate fractional positions and round only for display | 2, 3, 5 | 240 px |

The first two approaches lose information every frame. Even rounding to the nearest pixel introduces drift when the same error repeats. The third keeps the displayed position within half a pixel of the stored position. The visible steps still vary in size, so accurate speed alone doesn't guarantee smooth motion.

### Who needs the rounded value?

**Quantization** maps a range of values to one of a smaller set of possible outputs. A **quantization boundary** is the point in a system where you make that conversion. Choosing where it belongs means deciding which distinctions a consumer can safely lose.

In [the camera code](src/camera/camera_movement.c), `camera->x` retains fractional pixels. Each frame, [`meadow_view()`](src/meadow_view.c) uses `roundf()` to produce a whole-pixel camera position shared by drawing, culling, and mouse picking. If drawing rounds 31.8 to 32 while picking truncates it to 31, the leftmost screen pixel shows column 1 but selects column 0. Sharing the conversion keeps those decisions consistent.

There are two separate sources of error here. A binary float approximates 5/3. Truncating that approximation discards about two-thirds of a pixel per update. Changing `float` to `double` reduces the first error and leaves the second intact.

### Where it transfers

| System | Decision | What can go wrong |
|---|---|---|
| Billing | Specify whether the contract rounds each line or the invoice total, including how ties are handled. | Three charges of 0.4 cents each round individually to zero cents. Their sum rounds to one cent. |
| Simulation | Run whole ticks and carry unused elapsed time into the next frame. | With 10 ms ticks, repeatedly discarding the last 6 ms of each 16 ms frame slows the simulation. |
| Scheduling | For a minimum delay, round the deadline up to the next supported clock tick. | Rounding to nearest can let a task run early. |
| Telemetry | Choose histogram boundaries around the latency thresholds you need to query. | A single 100–200 ms bucket cannot tell you how many requests exceeded 150 ms. |
| Storage and APIs | Decide whether a millisecond timestamp preserves enough information for event ordering. | Distinct events can share a timestamp. Preserve a sequence number when order matters. |

The governing rule comes from the consumer. A posted amount may already be final under a billing policy. A rounded camera position can be discarded after the frame. Ask which value the next operation should inherit, and whether a remainder needs to survive.

**Try it.** Predict the results of moving 240 pixels in one second split into 60, 144, and 300 equal updates. Compare truncating each displacement, rounding each displacement, and rounding the accumulated position. Repeat in reverse. Which errors grow with the number of updates? Which stay bounded? Then try storing a whole-pixel position plus a separate fractional remainder.

### Read further

- [Maddy Thorson — Celeste & TowerFall Physics](https://www.maddymakesgames.com/articles/celeste_and_towerfall_physics/index.html). Follow `xRemainder` through `MoveX()` to see how integer positions can preserve fractional motion across updates.
- [Glenn Fiedler — Fix Your Timestep!](https://gafferongames.com/post/fix_your_timestep/). Trace the accumulator through a frame that ends between simulation ticks. What plays the role of the fractional pixel?
- [Unity — PixelPerfectRendering](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/U2D.PixelPerfectRendering.html). See how a rendering API can snap sprites while preserving their underlying transforms.
- [David Goldberg — What Every Computer Scientist Should Know About Floating-Point Arithmetic](https://docs.oracle.com/cd/E19957-01/806-3568/ncg_goldberg.html). Start with “Rounding Error” and “Relative Error and Ulps” for the distinction between absolute error and error relative to the size of a value.

## Putting it together

### One click to water a crop

Consider a future interaction with the camera at `(40, 25)` and the mouse at `(63, 39)`. Adding the camera offset gives the world point `(103, 64)`. With 32-pixel tiles, that selects column 3, row 2. The Y-coordinate falls exactly on the inclusive top edge of row 2.

| Discipline | Responsibility in this interaction |
|---|---|
| Mathematics | Convert the mouse position from screen to world coordinates. |
| Computational geometry | Check the world point against the farm's half-open bounds. |
| Algorithms | Compute the tile indices directly from the validated point. |
| Systems programming | Access row 2, column 3 in the chosen layout and preserve all other cells. |
| Computer architecture | Organize tile data so scanning the field later uses nearby memory. |
| Software architecture | Let the simulation decide whether watering is allowed. |
| Game engines | Draw the updated crop when it intersects the viewport. |

### Choosing a follow-up

Choose the discipline that explains the current uncertainty. Each topic can be explored independently.

| Index | Discipline | Skill to practice |
|---:|---|---|
| 1 | Software architecture | Choose boundaries and evaluate dependencies. |
| 2 | Systems programming | Reason about representation, lifetime, and mutation. |
| 3 | Algorithms and data structures | Predict how work and storage grow. |
| 4 | Computer architecture | Explain observed performance and design measurements. |
| 5 | Mathematics | Generalize transformations and identify invariants. |
| 6 | Computational geometry | Reason about boundaries and spatial relationships. |
| 7 | Game engine internals | Connect the preceding disciplines in an interactive program. |

### A reusable engineering checklist

Use these questions when comparing designs for the farm or any other project.

1. What information does the system require?
2. Which values are authoritative, and which can be derived?
3. Which operations must the representation support?
4. Which properties must remain invariant?
5. Which decisions should each component own or hide?
6. How will time and memory requirements change as the workload grows?
7. Which assumption is most likely to change, and what would that change cost?
8. What small example, boundary case, or measurement could reveal a mistake?
