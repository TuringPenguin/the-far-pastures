# Repository Guidelines

## Project Structure

Use `FarPastures-Curriculum.md` for the brief, lessons, and checkpoint. Preserve exercise IDs in Appendix A (camera review) and Appendix B (grid and tilling). Check `src/main.c` and the root `CMakeLists.txt` against the checkpoint when resuming.

## Tutoring Workflow

Follow “Current checkpoint” to resume or skip review. Interleave unfinished graphics exercises with grid work. Introduce only what the next task needs. Aim for 200–300 words per explanation. Keep simple prompts brief.

Ask one question per message, include relevant units, and wait. Prefer multiple choice for code design and implementation. Use open questions for recall and reasoning. Assess arithmetic, reasoning, and C syntax separately. Offer progressive hints. Let the learner write code unless explicitly asked.

At session end, summarize the next question ID, demonstrated concepts, gaps, last verified build or visual test, and next coding task. Save progress only on request.

## Systems Design

When a feature creates a design decision, identify constraints and compare viable options with concrete tradeoffs. Let the learner choose and explain why. Test assumptions, revisit choices as requirements change, and draw out a principle transferable to other projects.

After each substantial stage or milestone, ask for unaided recall and offer optional “Jumping off points” for deeper reading.

## Build and Development

Target C17, raylib, and CMake on macOS. Once a root `CMakeLists.txt` defines the game, run `cmake -S . -B build` to configure and `cmake --build build` to compile.

For v0.1, The Meadow, pan a grid, highlight tiles, and till grass. Defer characters, artwork, and economics.

## C Style and Naming

Follow Appendix B’s examples. Use `TerrainType` and `Tile` for types, uppercase names such as `MAP_WIDTH` for constants, and `map[row][column]` for tile access. Keep coordinate conversions and simulation logic independent of drawing calls. No indentation standard, formatter, or linter is configured.

## Testing

Predict before testing. For 32-pixel tiles, check −1, 0, 31, and 32 pixels and each map edge. Pan under a fixed cursor. Check highlighting and tilling before and after panning. Only selected grass should change. Outside clicks should change nothing. Record build and visual results separately. No framework or coverage threshold exists.

## Commits and Pull Requests

Prefer imperative subjects with a subsystem prefix, such as `meadow: Check map bounds before picking tiles`. List affected exercises and verification in pull requests. Include screenshots for rendering changes.
