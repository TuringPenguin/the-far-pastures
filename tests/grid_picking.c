#include "world/grid.h"
#include <stdio.h>

static bool check_pick(int mouse_x, int mouse_y, int camera_x, int camera_y,
                       int tile_width, int tile_height, int width, int height,
                       int column, int row)
{
    const TilePosition original = {2, 1};
    TilePosition result = original;
    const bool found = screen_to_tile(mouse_x, mouse_y, camera_x, camera_y,
                                      tile_width, tile_height, width, height, &result);
    // A negative expected index means no selection. A miss must preserve the output.
    const bool expected = column >= 0 && row >= 0;
    const TilePosition target = expected ? (TilePosition){column, row} : original;
    if (found == expected && result.column == target.column && result.row == target.row) {
        return true;
    }
    fprintf(stderr, "Mouse (%d,%d), camera (%d,%d): expected found=%d output=(%d,%d), "
                    "got found=%d output=(%d,%d)\n",
            mouse_x, mouse_y, camera_x, camera_y, expected, target.column, target.row,
            found, result.column, result.row);
    return false;
}

int main(void)
{
    // Hold the cursor still and pan each axis across the same boundaries.
    const struct { int pixel, tile; } edges[] = {
        {-1, -1}, {0, 0}, {31, 0}, {32, 1}, {3199, 99}, {3200, -1}
    };
    for (size_t i = 0; i < sizeof edges / sizeof edges[0]; i++) {
        const int offset = edges[i].pixel - 64;
        if (!check_pick(64, 64, offset, 0, 32, 32, 100, 100, edges[i].tile, 2) ||
            !check_pick(64, 64, 0, offset, 32, 32, 100, 100, 2, edges[i].tile)) {
            return 1;
        }
    }

    // Different axis lengths expose transposed dimensions hidden by a square farm.
    if (!check_pick(239, 47, 0, 0, 48, 16, 5, 3,  4,  2) ||
        !check_pick(240, 47, 0, 0, 48, 16, 5, 3, -1, -1) ||
        !check_pick(239, 48, 0, 0, 48, 16, 5, 3, -1, -1)) {
        return 1;
    }
    return 0;
}
