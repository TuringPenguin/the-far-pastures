# The Far Pastures · Code map

**The First Harvest · Milestone 2 in progress.** The playable loop runs from tilling grass through harvesting and replanting a carrot. WASD moves the player. The camera follows within the field. Pond collision and saving are still ahead. See the [roadmap](../ROADMAP.md) for the rest of the milestone.

Start at [`main()` in src/main.c](../src/main.c#L240), about two thirds of the way down the file. Skim the loop once before jumping to helpers. Keep this [full-size diagram](frame.svg) beside the editor. Line numbers refer to the current snapshot and function names are search terms if the files move.

![Execution order down the left, corresponding C functions on the right, and the exit path across the bottom](frame.svg)

## What survives a frame?

[`main` creates the following state once](../src/main.c#L279-L288). Its lifetime ends when the game closes. The core functions receive values or pointers to this state. The static library holds no independent copy of the farm.

| Object | What it remembers | Where to look |
|---|---|---|
| `Tile map[10000]` | A flat 100 × 100 field, initially grass. Each tile owns its terrain, watered flag and an embedded crop. `CROP_NONE` means empty. | [Layout and index](../src/world/terrain.h#L8-L34) |
| `FarmStatus` | Active item, calendar day and number harvested. Starts with the hoe, day 1 and zero carrots. | [Definition](../src/main.c#L11-L17) · [Writes](../src/main.c#L35-L74) |
| `Player` | Fractional world position at the feet, speed (160 px/s) and facing. Starts at (400, 272) px facing down. | [Type](../src/player/player.h) · [Movement](../src/player/player.c) |
| `CameraState` | Top-left world position of the displayed field. Kept for clicks until the next movement step. | [Type](../src/camera/camera_movement.h) · [Follow](../src/camera/camera_movement.c) |
| `CameraClock` | Last timestamp and whether it is safe to subtract it. Focus changes reset the baseline. | [Type](../src/camera/camera_timing.h) · [Time step](../src/camera/camera_timing.c#L3) |
| SDL handles | Window and renderer. Exit and initialization failures share the cleanup path. | [Startup](../src/main.c#L240-L278) · [Cleanup](../src/main.c#L347-L356) |

Two values are **derived**. [`MeadowView`](../src/meadow_view.h) is a temporary snapshot of rounded camera coordinates and an optional selection. Read `selected` only when `has_selection` is true. A crop's appearance and maturity come from its species and growth days. [`draw_plot`](../src/main.c#L96-L131) draws the stages and [`carrot_ready`](../src/world/farming.c#L3-L6) supplies the shared maturity check.

## Follow a step toward the east edge

[The loop](../src/main.c#L309-L320) reads held keys, moves the player, keeps the 20 × 28 px placeholder inside the field and derives the camera from the feet. Diagonal movement gives horizontal facing priority. Releasing the keys preserves facing.

At world x = 2796 px the camera starts at 2396 px. Walk right for 100 ms. The player moves 16 px, but the camera can only move 4 px before reaching the last 800 px of the field. The feet finish at screen x = 412 px. On the vertical axis, the toolbar leaves 544 px for the field, so the camera stops at y = 2656 px. [Drawing](../src/main.c#L172-L199) subtracts the rounded camera from the rounded world anchor.

## Follow one click from the window to memory

Try a left press with the watering can selected. Assume the tile is dry, tilled and planted. The example starts with the camera at **(40, 25) px**. Each pair below is horizontal first.

| Stop | Value to watch |
|---|---|
| [1 · `window_to_screen`](../src/main.c#L19-L33) | SDL converts the window position to **(63, 39) logical px**. The field occupies x in [0, 800) and y in [0, 544). The bottom 56 px belong to the toolbar. |
| [2 · `meadow_view`](../src/meadow_view.c#L4-L15) | Round the camera for picking. A button press uses the displayed camera, before this frame's movement. |
| [3 · `screen_to_tile`](../src/world/grid.c#L22-L39) | Add the camera to get **(103, 64) world px**. Check map bounds before dividing by 32 px per tile. Result is **column 3, row 2**. |
| [4 · `tile_index`](../src/world/terrain.h#L30-L34) | Row 2 starts at slot 200. Column 3 gives **203**. [The handler](../src/main.c#L64-L73) borrows `&map[203]`. |
| [5 · `water_tile`](../src/world/farming.c#L17-L24) | Set `watered` to true. Growth days stay unchanged. Repeating the press on wet soil returns false. |
| [6 · `draw_meadow`](../src/main.c#L201-L238) | Subtract the rounded camera from the tile's world origin (96, 64) to draw at **(56, 39) screen px** if the camera stays still. Wet soil gets a droplet. |

**Now walk right by 32 px** without moving the cursor. Hover moves to column 4, row 2, slot 204. The water stays at 203. Compare the [press snapshot](../src/main.c#L59-L64) with the [later hover snapshot](../src/main.c#L309-L330). A held mouse button does no extra work as the view moves.

## Follow a carrot across days

Each row starts from the previous result. The player can water bare tilled soil before planting, too.

| Player action | Code that decides | State after success |
|---|---|---|
| Hoe, left click | [`till_tile`](../src/world/terrain.c#L4-L15) | Grass becomes empty tilled soil. |
| Seeds, left click | [`plant_carrot`](../src/world/farming.c#L8-L15) | An empty tilled plot gains a carrot at zero growth days. Moisture survives. |
| Water, left click | [`water_tile`](../src/world/farming.c#L17-L24) | The soil holds water until the next day. |
| Space | [`handle_farm_event`](../src/main.c#L38-L49) → [`advance_field_day` and `advance_tile_day`](../src/world/terrain.c#L17-L30) | On day 2 the crop has one growth day. Every tile dries. Skipping water pauses growth while the calendar continues. |
| Water and advance five more times | [`CARROT_MATURITY_DAYS`](../src/world/farming.h) | Six watered days make the carrot ready on day 7 if no day was missed. |
| Right click with any item | [`harvest_carrot`](../src/world/farming.c#L26-L33) → [counter update](../src/main.c#L71-L73) | Clear only the crop. The caller adds one carrot. A second click returns false, so the count stays at one. |

**Cost depends on the action.** A valid press targets one tile in constant time. [`visible_tiles`](../src/world/grid.c#L3-L20) restricts drawing to the visible rows and columns, 25 × 17 at the origin. Space visits all 10,000 tiles, including those outside the view. Player movement uses normalized input and a 100 ms step cap. Drawing another frame never advances a crop.

## How the code becomes a game

The arrows below show **build inputs**, separate from the calls in the frame diagram. [`run.sh`](../run.sh) configures [CMake](../CMakeLists.txt), builds the game target and launches it.

```text
camera_movement.c    camera_timing.c    meadow_view.c
grid.c               terrain.c          farming.c
player.c             vector2.c
                         │
                         ▼
                far_pastures_core ──────────┐
                  static library           │
                         │                 │
src/main.c + SDL3 ───────┤     tests/*.c ──┤
                         ▼                 ▼
                 the_far_pastures    8 test executables
```

Headers expose types and declarations. The small [`tile_index`](../src/world/terrain.h#L31) helper stays inline. [`normalize`](../src/math/vector2.c) is shared vector math. [`advance_tile_day`](../src/world/terrain.c#L17) is private to its source file. For an optional build exercise, [trace a harvest through the linker](../FarPastures-Jumping-Off-Points.md#trace-a-harvest-through-the-linker).

## Where to investigate a failure

| Symptom | Read the test first | Follow it into |
|---|---|---|
| Camera jumps after refocusing | [camera_timing.c](../tests/camera_timing.c) | [Clock baseline and cap](../src/camera/camera_timing.c) |
| Diagonals move faster | [player_movement.c](../tests/player_movement.c) | [Movement and facing](../src/player/player.c) |
| Camera overshoots a field edge | [camera_movement.c](../tests/camera_movement.c) | [Follow limits](../src/camera/camera_movement.c) |
| Hover shifts at a half pixel | [meadow_view.c](../tests/meadow_view.c) | [Camera rounding](../src/meadow_view.c) |
| An outside click selects a tile | [grid_picking.c](../tests/grid_picking.c) | [Bounds and conversion](../src/world/grid.c#L22) · [types](../src/world/grid.h) |
| The hoe changes the wrong cell | [terrain.c](../tests/terrain.c) | [Checked tilling](../src/world/terrain.c#L4) |
| A dry crop grows overnight | [field_day.c](../tests/field_day.c) | [Field traversal](../src/world/terrain.c#L25) |
| A crop can be harvested twice | [farming.c](../tests/farming.c) | [Maturity and removal](../src/world/farming.c) |

**Review boundary.** These eight tests exercise the C core. They don't drive SDL events, check toolbar pixels or assert the actual `FarmStatus` counter. If a crop disappears but the count is wrong, inspect the handler in `main.c` even when the farming test is green. The grid arithmetic assumes the rounded camera and pixel sums fit in `int`.
