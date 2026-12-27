# The Far Pastures roadmap

Build a home on Verdantia, learn from a neighboring world and bring a discovery back to the orchard. Keep hand cultivation viable, travel reversible and the pace player-directed. The first release aims for one satisfying arc across Verdantia and Pelagia. More planets, full planetary economies and a second campaign require fresh scope decisions.

[Current state](PROGRESS.md) · [Engineering curriculum](FarPastures-Curriculum.md) · [Game design brief](FarPastures-Curriculum.md#game-design-brief)

## Playable milestones

Each row ends in a demonstration. Numbers express a suggested order. The dependency column determines what can move. Ship a thin path through each loop before adding content. Keep earlier loops playable.

| Milestone | Needs | Done when a player can… | Limit the first version |
|---|---|---|---|
| 1 · The Meadow (v0.1) | SDL3 window, camera and picking | Launch under SDL3, pan and hover with parity, till one grass tile and see it remain changed after panning away and back. Outside clicks are harmless. Headless boundary tests pass. | One field, simple shapes, no character or save. |
| 2 · The First Harvest | 1, reliable selection and terrain | Walk around a pond, till, plant, water, advance a day and harvest once. Give a sample to the botanist, try a research device and bring a discovery home from a test trip. Demonstrate a changed second planting. | One crop, one obstacle, a counter, a short interaction and the expedition below. No full inventory, power grid or generated world. |
| 3 · The Homestead | 2, stable action and day rules | Store produce, sell a surplus, buy seed, craft and place a useful structure, save, quit, reload and continue the next day. Load an earlier fixture and recover from a bad file. | One vendor, tool set and recipe. Save both small plots and the unlock. |
| 4 · The Laboratory | 2's experiment and 3's durable state | Compare two experimental plots, satisfy branching prerequisites, explain a blocked discovery and use the result to grow a crop under a new condition. Reload without duplicate rewards. | A small research graph and journal. Defer a general graph editor. |
| 5 · The Automated Farm | 3's construction and 4's unlock | Power a pump, process a harvest and have a hauler deliver it. Interrupt power or fill the destination, then recover without losing or duplicating goods. | One chain, limited storage, one robot. Defer programmable fleets. |
| 6 · The Second Planet | 2's round trip, 3's saves and 4's research. Use 5 for a powered gate. | Restore the community gateway, establish a Pelagian plot despite scarce soil, save there and return with a cultivation technique that changes the home farm. Both farms retain their identities. | Two authored regions. Optional seeded outskirts only after the route works. |
| 7 · The Living Universe | 5's production rules and 6's two farms | Spend a week away, return to predictable growth, power use and blocked deliveries, then repeat through a save with equivalent results within an agreed time budget. | Explicit away rules per system. Parallel execution requires measured benefit. |
| 8 · The Settlement | 3's transactions and 4's project flags. Can start before 5–7. | Meet a botanist on a schedule, complete a shared greenhouse project, see changed dialogue, trust and local prices, and revisit after reload. | One relationship and one market response first. Defer population-scale simulation. |
| 9 · Release | Accepted farming, research, travel, community and away loops | Install a packaged build on a clean Mac, learn the controls, complete the arc, return home and resume a supported older save. Check accessibility, pacing, performance, credits and distribution rights. | One supported platform. Cut optional breadth before weakening saves or the return journey. |

## The first expedition

1. **Play the harvest by itself first.** A day button and a visible plot state suffice. Leave a repeatable seed source so spending the first crop cannot strand the player.
2. **Make science useful immediately.** Trade a specimen for a prototype irrigator. Offer a manual control plot. Compare what needs watering the following morning.
3. **Borrow the observatory's experimental gate.** Visit a single hand-authored Pelagian tide pool and bring back a sample. Try its salt tolerance on the same crop at home. The player can now use brackish pump water on the treated plot and reserve fresh water for the other. Keep home in memory, pause the inactive plot and guarantee a free return. Prototype this before building the Homestead. A permanent gateway still requires restoration in milestone 6.

These are proposed playtests. If the return trip changes no farming decision, fix the reward before building another region. If the trial is too large, shrink the destination to one screen and the dialogue to a prompt. Keep the round trip.

## Scope checks

From the first slice, make feedback legible without color alone, test controls and observe where a player gets stuck. Try one original sprite and audio cue once actions work. Integrate polish, playtesting, profiling and clean builds along the way. At every milestone demonstrate the loop from a known starting state, record a failure case and decide what to cut or deepen. Multiplayer, a general engine and a content quota are outside the release plan.
