# The Far Pastures
## A pastoral science-fiction farming game in C • Complete curriculum

**For Codex.** Use this document as the project brief, syllabus and exercise bank. Begin at the checkpoint below when the learner asks to start. Everything needed for the lesson is in this document. The learner writes the game. Treat the curriculum as a sequence of lessons, not an instruction to generate the entire program.

### Current checkpoint

- **Resume at G6 — terrain storage design, before G6.1** (Phase II, Chapter 5, Appendix B). The learner paused here for the reading on quantization. No storage choice has been made. Start with the tradeoffs below, ask the one question, and wait.
- **Opening question.** “For our 100 × 100 farm, which layout would you choose for the first tillable map, and why? A. A two-dimensional array of tiles. B. A flat array of tiles. C. Separate arrays for each property.”
- **Tradeoffs.** A and B both store tiles contiguously in C. A gives direct `map[row][column]` access. B uses an explicit row stride and accommodates runtime dimensions. C can improve locality for scans of a single field once tiles have multiple properties, but requires keeping fields aligned by index. Discuss the workload before deciding. The learner wants concrete architectural tradeoffs and is comfortable with advanced engineering topics.
- **Next exercise and code.** After the layout choice, ask G6.1 about hoe behavior on grass, water and already tilled soil. Then have the learner define `TerrainType` and `Tile` per Appendix B for a tile-based layout, initialize grass once before the loop, and render from the chosen storage. G6.2 adds one valid change per click. G6.3 checks other tiles and outside clicks before and after panning.
- **Completed through G5.3 and P1.22** (2026-12-24). The C17 raylib game renders a 100 × 100 checkerboard of 32 × 32 pixel tiles. It culls offscreen tiles, pans with normalized WASD input at 240 px/s, checks world bounds before division, and outlines a valid selection in orange. Terrain storage and tilling are still pending.
- **Demonstrated concepts.** Half-open bounds, inverse camera translation, output pointers, delta time, vector normalization and shared pixel rounding. The learner explained why fractional camera state must survive between frames. Reinforce the difference between float-to-int truncation and integer division, and revisit pointer syntax as needed. See [Quantization boundaries](FarPastures-Jumping-Off-Points.md#8-quantization-boundaries).
- **Build** (2026-12-24). Both `cmake -S . -B build` and `cmake --build build` passed. Isolated movement checks covered 60 and 144 FPS.
- **Visual tests** (2026-12-24). The learner confirmed WASD direction, consistent diagonal speed, hover highlighting while panning, changing selection under a stationary cursor, dark gray beyond the map and no highlight outside it.

### Tutoring instructions

1. Ask one focused question at a time. Include the relevant numbers and units. Wait for an attempt. If the learner answers several parts, evaluate them together and resume at the first unanswered part.
2. Use a precise, formal tone. Evaluate arithmetic, reasoning and C syntax separately. Accept equivalent derivations. On an error, use the smallest counterexample that exposes it. Ask what the learner predicts before running a test.
3. When spatial reasoning is difficult, draw an aligned diagram with labeled world and screen coordinates. Use green for the map, gray for unused space and orange for the origin. Leave the unknown label blank.
4. Introduce terminology after the learner has encountered the problem. Offer hints progressively. Leave the solution and implementation to the learner unless explicitly requested. If asked to implement something, respect the requested scope.
5. During coding lessons, inspect the available project first. Ask the learner to write a small function, test a boundary case, integrate it, then describe the visible change. Distinguish a successful build from a verified running demonstration.
6. Support review, hint, pause, skip and resume requests. At session end provide a short checkpoint with the next question ID, demonstrated concepts, outstanding gaps and last verified build. If the learner asks to save progress, update the checkpoint in a writable copy or provide text to paste into it.
7. At each milestone, ask the learner to reconstruct a key result without notes. Advance based on demonstrated understanding. Avoid making optional advanced topics prerequisites for an early playable farm.

## Game design brief

The player starts with a small homestead in an agricultural research community. A day might include tending an orchard, repairing an irrigation pump, meeting a botanist and observing a distant planet through a village telescope. At the highest development level on each planet, the player can restore or build a gateway. Each destination presents a distinct ecological problem. Existing homes and relationships persist.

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

Develop Verdantia first. A proposed initial release includes Verdantia and Pelagia. The other worlds are expansion candidates. Test portal travel with two tiny maps before investing in second-world content.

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

### Working technical decisions

Use C17, raylib, CMake and a macOS desktop target for a single-player game. Start with a top-down orthogonal grid, 32 × 32 pixel tiles, continuous character positions, tile-based interactions, original 2D sprites and simple collision tests. Use fixed simulation ticks once the first map renders. Defer multiplayer. Keep simulation state independent of drawing calls.

### Milestones

| Version | Demonstration |
|---|---|
| 0.1 · The Meadow | Open a window, draw and pan a terrain grid, highlight tiles and modify grass. |
| 0.2 · The Homesteader | Walk an animated character around a cottage, trees, rocks and water with camera following and collisions. |
| 0.3 · The First Harvest | Select tools, till, plant, water, sleep and harvest into inventory. |
| 0.4 · A Working Farm | Buy seeds, sell crops, craft, build, experience seasons and weather, save and reload. |
| 0.5 · The Village | Meet three to five residents with schedules, dialogue, relationships and requests. |
| 0.6 · The Agricultural Scientist | Record observations, complete research and use a greenhouse. |
| 0.7 · The Automated Homestead | Operate solar panels, batteries, irrigation, processors and agricultural robots. |
| 0.8 · The Observatory | Survey another world and restore a gateway through a community project. |
| 0.9 · Beyond the Meadow | Visit a second planet, grow a local crop and return to an intact first farm. |
| 1.0 · The Far Pastures | Complete two planetary arcs, balance progression, polish presentation and test distribution. |

## Curriculum • 25 phases, 79 chapters

Each chapter gives a guiding question, the concepts to derive and a practical task. Treat the end-of-phase demonstration as a way to check understanding.

### Phase I • Computer graphics fundamentals

#### Chapter 1 — Pixels and raster displays

**How does a window represent an image?**

Pixels, raster order, framebuffers, RGB and alpha, zero-based indices, resolution and frame timing.

Open an 800 × 600 window. Draw a pixel, rectangle, circle, coordinate label and frame counter. Test the last pixel on each edge.

#### Chapter 2 — Coordinate systems

**How can a stationary tree have different coordinates?**

Origins, units, axes, local space, translation and its inverse.

Reconstruct both conversions. Draw three stationary points and test screen-to-world round trips.

#### Chapter 3 — Cameras

**Which part of a larger world appears in the window?**

Viewport, following, clamping, independent axes, negative origins, centering, scaling and interpolation.

Test oversized, equal and undersized maps. Follow a moving marker, then add zoom and optional smoothing. Predict the point beneath the cursor before zooming.

#### Chapter 4 — Visibility and clipping

**When can an object's anchor be offscreen while the object remains visible?**

Half-open intervals, bounding boxes, rectangle intersection, clipping and culling.

Draw a partially visible building, visualize both rectangles and count visible objects. Compare rejecting a whole object with clipping its visible portion.

**Phase demonstration** — Pan across a world, preserve object positions and explain what happens at every boundary.

### Phase II • Tile maps and terrain

#### Chapter 5 — Grid coordinates

**How does map[2][3] acquire a world position?**

Rows, columns, anchors, scaling, integer division, floor and inverse mapping.

Use Appendix B. Draw 10 × 10 and then 100 × 100 grids. Test rectangular tiles, edge clicks and negative camera coordinates.

#### Chapter 6 — Arrays and memory

**How does a rectangular farm fit into linear memory?**

Row-major ordering, pointer arithmetic, allocation, ownership, bounds and cache locality.

Implement fixed and dynamically allocated maps. Derive indexing, validate dimensions, compute bytes, test retrieval and release memory.

#### Chapter 7 — Terrain representation

**Which properties belong to a tile and which belong to its type?**

Enums, structs, metadata tables, ground layers and occupancy.

Represent grass, dirt, tilled soil, sand, stone, water, mountain and road. Give walkability and cultivation independent rules. Ensure a blocking tree can occupy grass without replacing its soil.

#### Chapter 8 — Mouse interaction

**Which tile is the cursor pointing at after the camera moves?**

Screen-to-world and world-to-grid conversions, hover, button transitions, dragging and reach.

Highlight the hovered tile, display its indices, paint valid cells and reject clicks in empty margins. Check the selection after panning and zooming.

**Phase demonstration** — Show an interactive agricultural map editor with bounded input.

### Phase III • Game architecture

#### Chapter 9 — The game loop

**Why might the same crop grow at different rates on two computers?**

Elapsed time, fixed ticks, accumulator, input, simulation, interpolation, rendering and shutdown.

Separate input, update and render. Add pause, speed control and single stepping. Compare the same simulated duration at two frame rates.

#### Chapter 10 — Organizing a C application

**Which modules own resources and which consume them?**

Headers, translation units, linking, internal linkage, interfaces, error paths and assertions.

Introduce game, camera, map, input and renderer modules as needed. Add CMake targets for the app and independent math tests. Document initialization and cleanup order.

#### Chapter 11 — Game state

**What must survive when a scene is reloaded?**

Persistent and transient data, simulation ownership, input state, rendering caches, transitions and reproducibility.

Separate the farm model from textures and window state. Run a deterministic update without drawing and compare its result with a rendered run.

**Phase demonstration** — Advance the same farm with and without rendering and compare simulation state.

### Phase IV • Player movement

#### Chapter 12 — Vectors

**How do positions differ from displacements?**

Addition, subtraction, scalar multiplication, length, normalization, distance and velocity.

Compute movement toward a target. Compare axial and diagonal inputs and handle a zero direction.

#### Chapter 13 — Character movement

**How far should a player travel in one second?**

Time units, speed, normalized input, walking, running and camera tracking.

Move a rectangle with WASD, add running and follow it across map edges. Compare diagonal and straight-line distances over equal elapsed time.

**Phase demonstration** — Navigate a large field with predictable speed at different rendering rates.

### Phase V • Collision detection

#### Chapter 14 — Geometric collision detection

**When do two shapes overlap or merely touch?**

Points, AABBs, circles, normals, penetration and resolution.

Draw collision shapes separately from sprites. Test touching edges, corner contact and overlapping starts.

#### Chapter 15 — Tile-based collision

**Which tiles can block a moving character?**

Candidate cells, axis resolution, sliding, passable bridges and high-speed tunneling.

Block water, walls and buildings. Slide along a wall, cross a bridge, and test narrow passages and large movement steps.

**Phase demonstration** — Walk around a pond and cottage without crossing blocked cells or sticking at corners.

### Phase VI • Pixel art and animation

#### Chapter 16 — Textures and sprites

**How does one image supply many terrain and character frames?**

Texture memory, sprite sheets, atlases, source and destination rectangles, alpha, filtering and alignment.

Load a small original sheet, select a frame, resize it and check seams during camera motion. Release textures at shutdown.

#### Chapter 17 — Character animation

**What chooses the next visible frame?**

Timers, state machines, direction, action duration and transitions.

Animate idle, walking and running. Extend to watering, digging, harvesting, chopping and fishing as those mechanics arrive. Test interruptions.

#### Chapter 18 — Rendering layers

**Why should a character disappear behind a tree canopy?**

Ground, objects, foreground, anchors, Y ordering, occlusion and tie breaking.

Walk in front of and behind trees and fences. Sort by the correct contact point and test equally positioned objects.

**Phase demonstration** — Demonstrate an animated character exploring a cottage, orchard and small solar installation.

### Phase VII • Interaction and inventory

#### Chapter 19 — Interaction systems

**Which action should occur when multiple targets are nearby?**

Reach, facing, context, target validation and input priority.

Collect an object, inspect a machine, read a sign and open a door. Decide how a menu blocks underlying actions.

#### Chapter 20 — Items and inventories

**What distinguishes a seed type from the seeds in one slot?**

Type IDs, definitions, instances, durability, stacks, capacity, equipment and ownership.

Represent seeds, produce, tools, materials, components, samples and food. Add and remove items while preserving counts when storage fills.

#### Chapter 21 — Inventory interface

**What happens if only part of a stack fits?**

Slots, hotbar, drag state, tooltips, partial transfers and cancellation.

Pick up, split, transfer, equip and drop stacks. Test moving into occupied slots and closing a container during a drag.

**Phase demonstration** — Collect a seed, select a tool and move produce between player storage and a chest.

### Phase VIII • Farming simulation

#### Chapter 22 — Soil representation

**Which properties change independently on one plot?**

Tilling, moisture, nutrients, fertility, irrigation, drainage and environmental modifiers.

Create adjacent plots with different moisture. Water one and check that terrain and neighboring plots remain consistent.

#### Chapter 23 — Crop representation

**Which data belongs to a species and which to a planted specimen?**

Growth stages, age, seasons, water needs, yield, regrowth and tolerance.

Model seed, seedling, immature plant, maturity and harvest. Compare a single-harvest crop with a regrowing one.

#### Chapter 24 — Agricultural tools

**Which actions are valid for a selected plot?**

Tool state, timers, reach, upgrades, area effects and resource consumption.

Begin with hoe and watering can. Extend to shovel, axe, pickaxe, scythe, scanner and soil analyzer. Test invalid targets without spending resources.

#### Chapter 25 — Crop growth simulation

**When does a crop need to be updated?**

Daily events, accumulated conditions, missed watering, weather modifiers and inactive plots.

Plant and water seeds, advance days, harvest once and test full inventory. Compare repeated daily updates with an elapsed-time prediction.

**Phase demonstration** — Demonstrate a first harvest from untouched grass through produce in inventory.

### Phase IX • Time, seasons and weather

#### Chapter 26 — Game time

**How should real seconds become game days?**

Scaling, modular arithmetic, hours, sleeping, scheduled events and rollover.

Advance to midnight, sleep across a date change and pause time. Ensure daily events run once.

#### Chapter 27 — Seasons

**What changes at a seasonal boundary?**

Calendar rules, crop suitability, daylight, temperature, wildlife and festivals.

Define a short test year. Grow a crop across a season change and explain the outcomes indoors and outdoors.

#### Chapter 28 — Weather simulation

**How can weather vary while remaining reproducible?**

Seeds, weighted choices, conditional transitions and environmental modifiers.

Generate a forecast with clear skies, clouds, rain, snow, fog, wind, meteor showers and auroras. Test watering effects and reproducibility.

**Phase demonstration** — Advance a farm through seasonal transitions with predictable event timing.

### Phase X • Economy

#### Chapter 29 — Currency and commerce

**What must change together when a purchase succeeds?**

Integer prices, affordability, inventory capacity and transaction consistency.

Create a seed vendor, produce market and shipping service. Reject unaffordable or oversized purchases without losing currency.

#### Chapter 30 — Agricultural economics

**Which crop best fits a particular farm's constraints?**

Revenue, cost, profit, land use, harvest frequency, opportunity cost and seasonal planning.

Compare two crops over a season. Add a produce contract and equipment investment. Track the effects of demand and limited growing days.

**Phase demonstration** — Complete the loop from buying seed to reinvesting proceeds from a harvest.

### Phase XI • Crafting and construction

#### Chapter 31 — Crafting

**How do resources become a working machine?**

Recipe data, prerequisite graphs, workstations, timers and atomic consumption.

Build paths from wood to planks, stone to bricks, ore to ingots, copper to wiring, motor to pump, glass to greenhouse and sensors to scanner. Test missing ingredients and blocked outputs.

#### Chapter 32 — Building placement

**Can every cell in the proposed footprint be occupied?**

Occupancy layers, rotation, terrain restrictions, cost, demolition and upgrades.

Preview a multi-tile greenhouse. Validate the whole footprint before charging. Test rotation, collision and placement at the last map column.

#### Chapter 33 — Domestic customization

**Which objects can coexist on the same tile?**

Furniture, fences, paths, decorations, storage, entrances and interior maps.

Furnish a cottage, place a path and expand a room. Check that the entrance remains usable.

**Phase demonstration** — Customize a homestead with crafted equipment, furniture and a greenhouse.

### Phase XII • Persistence

#### Chapter 34 — Serialization

**Which bytes describe a farm after the process exits?**

Text and binary formats, endianness, padding, stable IDs, versioning and validation.

Design an explicit schema for terrain, crops, buildings, time, inventory, money and player state. Explain how references survive pointer changes.

#### Chapter 35 — Save and load systems

**How can a saved farm be verified?**

Round trips, multiple slots, autosaving, migrations and incomplete saves.

Reload a planted farm, verify the next day's harvest, and test truncated data without losing the last valid save. Extend the schema for residents, research and planets as they arrive.

**Phase demonstration** — Exit, reopen and continue the same game with equivalent state.

### Phase XIII • NPC simulation

#### Chapter 36 — Entity management

**How can a villager keep an identity when storage moves?**

Dynamic arrays, pools, handles, generational indices, lifetimes, deferred deletion and spatial indexing.

Create and remove residents, reuse a slot and prove that an old reference cannot control a new resident.

#### Chapter 37 — Graph theory

**How can a farm become a navigation graph?**

Vertices, edges, adjacency, connectivity, weights, paths and traversal.

Convert walkable cells into a graph. Compare road costs, blocked edges and disconnected districts.

#### Chapter 38 — Pathfinding

**Which route should a resident take to work?**

Breadth-first and depth-first traversal, Dijkstra, A*, heaps, heuristics and route reconstruction.

Visualize visited cells. Compare an unweighted maze with a longer but cheaper road. Test an unreachable destination and a new obstacle.

#### Chapter 39 — NPC schedules

**What should a resident do when rain interrupts a route?**

Finite states, event queues, conditional schedules, navigation and interruptions.

Schedule a botanist at home, laboratory, café, greenhouse and observatory. Handle delayed arrivals, weather, sleep and day changes.

**Phase demonstration** — Observe residents following routines and adapting when the route to work is blocked.

### Phase XIV • Dialogue and relationships

#### Chapter 40 — Dialogue systems

**How does a conversation respond to prior choices?**

C strings, text layout, dialogue nodes, branches, flags, external content and simple scripts.

Build a branching conversation with the botanist. Test returning after a discovery and revisiting a completed branch.

#### Chapter 41 — Relationships

**How can shared activities change a character's behavior?**

Familiarity, friendship, trust, preferences, gifts, projects, optional romance and household life.

Give three residents distinct interests. Make one relationship change unlock a conversation or shared activity. Preserve it across saves.

#### Chapter 42 — Quests and community projects

**How can the game recognize that a request is complete?**

State machines, predicates, event subscriptions and dependencies.

Build agricultural requests, equipment repair and a scientific project. Accept evidence once and prevent repeated rewards.

**Phase demonstration** — Complete a community greenhouse project with residents whose dialogue reflects its outcome.

### Phase XV • Scientific research and technology trees

#### Chapter 43 — Technology as a graph

**How can one discovery depend on several disciplines?**

Directed acyclic graphs, prerequisite sets, cycle detection and topological sorting.

Model the four proposed research paths. Detect a missing prerequisite and a deliberately introduced cycle before play.

#### Chapter 44 — Research progression

**What counts as evidence for an unlock?**

Observation records, specimens, knowledge, buildings, specialists and environmental discoveries.

Implement a soil experiment, equipment submission and research reward. Test duplicate submissions and the first access path to each required item.

#### Chapter 45 — Technology tree interface

**How can the player see what blocks an invention?**

Node layout, edges, pan, zoom, hit testing, highlighting and tooltips.

Select a locked greenhouse node and show outstanding requirements. Complete them and verify the new gameplay capability.

**Phase demonstration** — Use research to solve an agricultural problem the current tools cannot handle.

### Phase XVI • Electricity and machinery

#### Chapter 46 — Electrical networks

**Which devices share a power source?**

Connected components, BFS, DFS, union-find, graph rebuilding and dynamic connectivity.

Connect solar panels, poles, pumps and storage. Cut a central link, identify the split and reconnect. Compare adding and deleting edges.

#### Chapter 47 — Energy simulation

**How long can a battery power a greenhouse?**

Power versus energy, timestep units, generation, consumption, capacity, deficits and priority allocation.

Simulate solar, wind, storage, furnaces, heaters, refrigeration and lab demand. Balance the energy ledger during a night with insufficient supply.

#### Chapter 48 — Automated agriculture

**When should a machine act without a command?**

Sprinkler coverage, sensor thresholds, automatic irrigation, temperature control, processors and seed dispensers.

Build a moisture-triggered pump. Test low power, overlapping coverage, saturated soil and recovery.

**Phase demonstration** — Operate a greenhouse through a changing day-night energy budget.

### Phase XVII • Robotics and automation

#### Chapter 49 — Agricultural robots

**How does a robot turn a goal into physical actions?**

Task states, navigation, tool use, carrying capacity, charging and recovery.

Assign watering, planting, harvesting, hauling and maintenance. Start with a robot carrying one harvest to a chest and returning.

#### Chapter 50 — Task scheduling

**What if two robots accept the same job?**

Queues, priorities, scheduling, reservations, contention, deadlock and starvation.

Add a second robot. Reserve jobs and storage, cancel a job mid-route and verify that abandoned reservations are reclaimed.

#### Chapter 51 — Programmable automation

**How could a player specify a simple farming rule?**

Optional Boolean logic, expression evaluation, parsers, interpreters, bounded execution and instruction dispatch.

Express a sensor condition and a greenhouse action. Test invalid input, conflicting actions and execution limits before considering a larger scripting language.

**Phase demonstration** — Delegate repetitive chores while keeping manual cultivation available.

### Phase XVIII • Ecology and exploration

#### Chapter 52 — Fishing

**How do location and time affect catches?**

Input timing, movement functions, weighted species tables, weather and collection records.

Prototype one fishing interaction. Compare pond and river distributions and log newly recorded species.

#### Chapter 53 — Livestock

**How should animal care affect a day's production?**

Shelter, feed, health, schedules, grazing and environmental preferences.

Model one animal's daily routine. Test shelter access, feed shortages and production after a skipped day.

#### Chapter 54 — Natural resources

**How does a landscape recover after gathering?**

Forests, mineral deposits, regeneration, foraging and geological surveys.

Implement a renewable grove and a limited deposit. Track depletion, restoration and discoveries in the player's journal.

#### Chapter 55 — Ecological simulation

**Which environmental effects are useful to the player?**

Population bounds, carrying capacity, pollination, soil recovery and seasonal migration.

Build a small pollination experiment with otherwise identical plots. Check long-run behavior, then expose one useful observation to the player.

**Phase demonstration** — Allow the player to investigate and influence an ecosystem outside the farm.

### Phase XIX • Procedural generation

#### Chapter 56 — Randomness

**How can the same world be reconstructed from a seed?**

Pseudorandom sequences, independent streams, distributions, weighted choices and sampling.

Generate resource locations twice with the same seed. Verify that a cosmetic random choice cannot rearrange terrain.

#### Chapter 57 — Terrain generation

**How can neighboring tiles share a coherent landscape?**

Interpolation, value and gradient noise, Perlin noise, amplitude, frequency, octaves and cellular automata.

Visualize intermediate height and moisture fields. Vary one parameter at a time and classify terrain.

#### Chapter 58 — World generation

**How should rivers, paths and resources relate?**

Biomes, mountains, forests, water, minerals, climate, habitats and authored landmarks.

Generate a wilderness region around a fixed settlement. Protect entrances and the observatory from accidental placement.

#### Chapter 59 — Generation validation

**Can every player reach the required resources?**

Flood fill, connectivity, placement constraints, repair and regeneration.

Test a batch of seeds. Report blocked starts, isolated portals and missing resources. Repair or reject invalid maps deterministically.

**Phase demonstration** — Recreate an accessible wilderness from a seed while retaining handcrafted story locations.

### Phase XX • Planetary architecture

#### Chapter 60 — Representing multiple worlds

**What belongs to the player, planet, region or tile?**

Stable world IDs, map collections, calendars, climates, local research, ownership and loading.

Model a universe containing planets, regions, maps and their crops, buildings and residents. Use two tiny test maps and verify independent changes.

#### Chapter 61 — Inactive-world simulation

**What happens to a farm while the player is away?**

Elapsed time, event scheduling, lazy evaluation, time aggregation, closed-form progress and synchronization.

Choose a policy for crops, power, NPCs and machines. Compare a week away with daily stepping, especially when storage fills or power fails.

**Phase demonstration** — Leave a growing farm, simulate another world and return to a consistent local state.

### Phase XXI • Portal systems

#### Chapter 62 — Planetary progression

**What establishes readiness for another world?**

Five development levels, local and global flags, unlock conditions and dependency checks.

Implement arrival through level-five portal activation. Show progress and unmet requirements without imposing a time limit.

#### Chapter 63 — Portal activation

**What should happen when the gateway has all but one requirement?**

Components, destination discovery, community restoration, stored power and calibration.

Test missing energy, incomplete research and repeated activation. Consume costs once and preserve a working return route.

#### Chapter 64 — Interplanetary travel

**Which data travels through a portal?**

Destination selection, transition states, loading, player inventory, arrival points, costs, return travel and recovery.

Travel from Verdantia to Pelagia, plant a local crop and return. Test an obstructed landing site, failed load and save immediately after arrival.

**Phase demonstration** — Complete a level-five gateway and a verified round trip between two persistent farms.

### Phase XXII • Advanced interplanetary simulation

#### Chapter 65 — Planetary specialization

**Why produce a resource on one planet rather than another?**

Comparative advantage, land, energy, climate constraints and production costs.

Compare Verdantian grain, Pelagian marine goods, Solaran minerals, Boreal heat-intensive production and Luminaran botanical products under a shared budget.

#### Chapter 66 — Interplanetary trade

**When does shipping become worthwhile?**

Transport costs, supply, demand, routing, contracts, transfers and market behavior.

Create one scheduled shipment. Prevent duplication when destinations fill or a save occurs in transit. Measure delivered cost.

#### Chapter 67 — Interplanetary agriculture

**Which crops can be cultivated away from home?**

Environmental compatibility, imported seeds, greenhouse controls, collections and adaptation.

Test a native and imported crop in two climates. Record conditions, costs and results in the botanical journal.

**Phase demonstration** — Make one meaningful cross-world production decision and preserve its consequences across saves.

### Phase XXIII • Presentation and atmosphere

#### Chapter 68 — Environmental animation

**Which motions communicate weather, time or activity?**

Wind, water, leaves, rain, snow, fireflies, clouds, turbines, machines, distant spacecraft, rings and portal effects.

Animate a field and turbine at two wind speeds. Keep visual effects independent of simulation timing.

#### Chapter 69 — Lighting

**How can a farm remain readable at night?**

Color multiplication, ambient tint, light maps, render textures, alpha, additive blending, attenuation and shaders.

Compare dawn, noon and evening. Add lit windows and a greenhouse without obscuring interactable objects.

#### Chapter 70 — Audio

**Which sounds should change with location and season?**

Ambient beds, footfalls, tools, machinery, wildlife, interiors, crossfades, music and mixing.

Walk indoors during rain. Adjust sound and music separately and limit repeated machine effects.

#### Chapter 71 — User interface

**How can the player inspect a complex farm without losing context?**

Inventory, calendar, clock, journal, encyclopedia, research, equipment, maps, relationships, travel, settings and accessibility.

Unify the early interfaces. Test keyboard navigation, legibility, focus, resizing and cues that remain clear without color.

**Phase demonstration** — Present a coherent day on the farm with readable controls and distinct planetary atmosphere.

### Phase XXIV • Performance engineering

#### Chapter 72 — Profiling

**Which operation is actually limiting the game?**

Wall time, CPU time, frame and tick distributions, profiling, flame graphs and regressions.

Create repeatable small and large farms. Measure idle, movement, daily updates and world transitions before optimizing.

#### Chapter 73 — Memory optimization

**How does data layout affect simulation cost?**

Caches, locality, padding, arrays of structures, structures of arrays, pools, arenas and fragmentation.

Measure the memory and traversal time of two crop layouts. Check equivalent outputs and choose the simpler adequate design.

#### Chapter 74 — Simulation optimization

**Which work can be avoided without changing the result?**

Spatial partitions, chunks, dirty flags, active lists, incremental updates, path caches and inactive maps.

Optimize one measured bottleneck. Compare state against a reference run and record before-and-after timings.

#### Chapter 75 — Rendering optimization

**What drives frame cost as the viewport grows?**

Culling, batching, atlases, render targets, draw calls, GPU buffers and transfers.

Compare full-map rendering with visible-cell iteration. Estimate how zoom affects tile count and verify the output visually.

#### Chapter 76 — Parallelism

**Which tasks can safely run independently?**

Threads, data races, synchronization, atomics, mutexes, job systems and double buffering.

Only if profiling warrants it, isolate a background task such as map generation. Compare deterministic results and synchronization costs against the single-threaded baseline.

**Phase demonstration** — Document reproducible performance measurements, correctness checks and the limits of the tested hardware.

### Phase XXV • Testing, balancing and release

#### Chapter 77 — Testing

**Which game properties must remain true after every update?**

Unit and integration tests, invariants, property-based tests, replay, regressions, memory and undefined behavior sanitizers.

Check inventory conservation, single harvests, legal occupancy, prerequisite consistency, portal transfers and save-load equivalence. Run a long simulation.

#### Chapter 78 — Game balancing

**Do mechanics support player choice and a low-pressure pace?**

Profitability, seasons, power budgets, research costs, relationships, automation, inflation, accessibility and playtesting.

Compare manual and automated farms. Track time to first harvest and gateway, identify forced waiting and remove unintended progression locks.

#### Chapter 79 — Distribution

**Can someone play without a development environment?**

Release builds, platform packaging, asset paths, licensing, configuration, save migration, crash reporting, documentation and continuous integration.

Build a release, check assets and licenses, test from a clean directory, load an older save and document installation and controls.

**Phase demonstration** — Distribute a tested desktop build with a playable farming and planetary progression loop.

## Subject index

| Foundation | Where to practice it |
|---|---|
| Arithmetic, algebra, coordinate geometry and inequalities | Camera positioning, boundaries, grid transforms and inventory quantities |
| Vectors, trigonometry, linear algebra and interpolation | Character movement, steering, sprite transforms and environmental animation |
| Discrete mathematics, Boolean logic and modular arithmetic | Calendars, interactions, recipes and machine conditions |
| Graph theory and algorithms | Resident navigation, research prerequisites, portals and electricity |
| Probability, statistics and numerical methods | Weather, ecological updates, noise, profiling and balancing |
| Optimization and economics | Crop selection, trade, capacity planning and robot scheduling |
| C, memory, operating systems and architecture | Allocation, file handling, cache locality, timing and concurrency |
| Data structures, AI and programming languages | Entity storage, planning, dialogue, scripting and automation |
| Simulation, persistence and testing | Tick ordering, inactive farms, schema migration and replay |

Learn these subjects when a concrete mechanic requires them. Advanced mathematics and concurrency are optional for the first farm.

## Planning estimates

The prior planning assumption was ten hours per week, including independent implementation and study. These cumulative ranges are speculative and depend heavily on art, narrative, tools and playtesting. They are not deadlines.

| Milestone | Cumulative hours |
|---|---:|
| Camera and tile map | 25–50 |
| Character movement and collision | 50–100 |
| Animated environment | 100–180 |
| Farming | 150–300 |
| Economy and persistence | 250–450 |
| Village and residents | 400–750 |
| Technology trees | 500–900 |
| Electricity and automation | 700–1,200 |
| First complete planet | 1,000–2,000 |
| Portal travel | 1,300–2,500 |
| Polished two-planet game | 2,000–4,000+ |

---

## Appendix A — Review I

Use numbered parts in order. Positions use signed integer coordinates. Assume an upper-left origin, positive X right, positive Y down, no zoom or rotation, one pixel per world unit, and point objects unless stated otherwise. Camera position gives the world location of the upper-left screen pixel. Use integer division in C. Screen dimensions are positive. For code use these independent types.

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

Use one prompt at a time. Let the learner derive each operation and write the C. Begin with a 10 × 10 farm, 32 × 32 tiles, no gaps, upper-left anchors, positive X right and Y down. The grid starts at world (0,0), camera (0,0), one world unit per pixel.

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
3. Build a minimal C17 raylib window in small steps. Draw two colors, verify the last row and column, then expand to 100 × 100. Keep graphics calls separate from coordinate conversions.

### G4 • Visible tiles
1. Which columns intersect a view starting at world X 17 and spanning 80 pixels? Use 32-pixel tiles.
2. Repeat with a right boundary exactly on a tile edge. Derive an exclusive loop end.
3. Clip to the map, including centered negative cameras. Compare with drawing all cells.

### G5 • Mouse picking
1. Given camera (40,25) and mouse (63,39), identify the selected tile. State the units at each step.
2. Move the camera while keeping the cursor fixed. Predict the selection, then test.
3. Highlight the selected tile only when inside the map. Test the last pixel of each edge.

### G6 • First gameplay action
1. Which terrain transitions should the hoe permit? Specify behavior for water, grass and already tilled soil.
2. Implement one click that changes one valid tile. Preserve all other cells.
3. Verify with a stationary camera, a moved camera, and an outside click. Record results and unresolved issues in the session checkpoint.

## Session checkpoint template

- Next question or task ID and prompt —
- Demonstrated concepts —
- Pending misconceptions or skipped parts —
- Most recent verified build or visual test —
- Next small implementation task —
