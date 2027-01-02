# The Far Pastures roadmap

Build a home on Verdantia, learn from a neighboring world and bring a discovery back to the orchard. Keep hand cultivation viable, travel reversible and the pace player-directed. The first release aims for one satisfying arc across Verdantia and Pelagia. More planets, full planetary economies and a second campaign require fresh scope decisions.

[Current state](PROGRESS.md) · [Work queue](PROGRESS.md#work-queue) · [Development agreement](DEVELOPMENT.md) · [Engineering curriculum](FarPastures-Curriculum.md) · [Game design brief](#game-design-brief)

## Playable milestones

Choose the next playable behavior here. Any associated study is elective. Each row ends in a demonstration. Numbers express a suggested order. The dependency column determines what can move. Ship a thin path through each loop before adding content. Keep earlier loops playable.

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
