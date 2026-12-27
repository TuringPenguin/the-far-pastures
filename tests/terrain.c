#include "world/terrain.h"
#include <stdio.h>

enum { WIDTH = 5, HEIGHT = 3 };

static int expect_rejected(Tile *map, TilePosition target)
{
    Tile before[WIDTH * HEIGHT];
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        before[i] = map[i];
    }

    const bool result = till_tile(map, WIDTH, HEIGHT, target);
    if (result) {
        fprintf(stderr, "Expected till_tile(%d,%d) to return false\n", target.column, target.row);
        return 1;
    }
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (map[i].terrain != before[i].terrain || map[i].watered != before[i].watered ||
            map[i].crop.species != before[i].crop.species ||
            map[i].crop.growth_days != before[i].crop.growth_days) {
            fprintf(stderr, "Rejected till at (%d,%d) changed slot %d\n", target.column, target.row, i);
            return 1;
        }
    }
    return 0;
}

int main(void)
{
    Tile map[WIDTH * HEIGHT] = {0};
    // (5,0) would alias (0,1) if we only checked the flattened index.
    const TilePosition outside[] = {
        { WIDTH, 0 }, { -1, 1 }, { 0, -1 }, { 0, HEIGHT }
    };
    for (size_t i = 0; i < sizeof outside / sizeof outside[0]; i++) {
        if (expect_rejected(map, outside[i])) {
            return 1;
        }
    }

    size_t expected = 0;
    for (int row = 0; row < HEIGHT; row++) {
        for (int column = 0; column < WIDTH; column++) {
            const TilePosition position = { .column = column, .row = row };
            const size_t index = tile_index(position, WIDTH);
            if (index != expected || map[index].terrain != GRASS) {
                fprintf(stderr, "Expected grass at (%d,%d) in slot %zu, got slot %zu\n",
                        column, row, expected, index);
                return 1;
            }
            if (!till_tile(map, WIDTH, HEIGHT, position)) {
                fprintf(stderr, "Failed to till grass at (%d,%d)\n", column, row);
                return 1;
            }
            for (size_t slot = 0; slot < WIDTH * HEIGHT; slot++) {
                const TerrainType want = slot == expected ? TILLED_SOIL : GRASS;
                if (map[slot].terrain != want || map[slot].watered ||
                    map[slot].crop.species != CROP_NONE || map[slot].crop.growth_days != 0) {
                    fprintf(stderr, "Tilling (%d,%d) left incorrect tile state at slot %zu\n",
                            column, row, slot);
                    return 1;
                }
            }
            map[expected].watered = true;
            map[expected].crop = (Crop){ CROP_CARROT, 2 };
            if (expect_rejected(map, position)) {
                return 1;
            }
            map[expected] = (Tile){ .terrain = WATER };
            if (expect_rejected(map, position)) {
                return 1;
            }
            map[expected].terrain = GRASS;
            expected++;
        }
    }
    return 0;
}
