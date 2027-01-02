# The Far Pastures

The Far Pastures is a pastoral sci-fi farming game about building a homestead in a small agricultural research community. You'll tend an orchard, study local plants with the village botanist, and help restore a gateway to other planets. Each world has its own ecological challenges, and you can always return home to try what you've learned on your farm.

In the current prototype of **The First Harvest**, you can walk through the meadow and grow carrots. The camera follows until it reaches the edge of the field. You can still walk to the edge and use tools on any visible tile. The field, day and carrot count reset when you restart the game.

## Build and play on macOS

With Homebrew and the Xcode Command Line Tools installed, run these commands from the repository root.

```sh
brew bundle install
./run.sh
```

After setup, run `./run.sh` to build and launch the SDL3 game.

## Controls

| Input | Action |
| --- | --- |
| W / A / S / D | Walk up / left / down / right |
| Mouse | Highlight a tile and inspect moisture and growth in the bottom bar |
| 1 / 2 / 3 | Select the hoe (default), carrot seeds or watering can |
| Left click | Use the selected item on one tile |
| Right click | Harvest one ripe carrot with any item selected |
| Space | Advance one day per press |
| Esc | Quit |

### Grow your first carrot

Till grass, select seeds and plant on the tilled soil. Select the watering can, water the plot and press Space. Repeat the watering and day advance until the carrot has had six watered days. Dry days pause growth. Right-click the orange carrot to harvest. The plot stays tilled and keeps any water applied that day, so you can plant again immediately. Seeds and water are unlimited in this prototype.

## Project links

[Code map and frame diagram](docs/code-map.md) · Trace a click, a growing carrot and the eight headless tests.

[Source](src/main.c) · [Game design](ROADMAP.md#game-design-brief) · [Current checkpoint](PROGRESS.md) · [Reading guide](FarPastures-Jumping-Off-Points.md)
