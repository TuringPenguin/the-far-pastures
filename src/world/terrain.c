#include "terrain.h"
#include <limits.h>

bool till_tile(Tile *map, int width, int height, TilePosition target)
{
    if (target.column < 0 || target.column >= width || target.row < 0 || target.row >= height) {
        return false;
    }
    const size_t index = tile_index(target, width);
    if (map[index].terrain == GRASS) {
        map[index].terrain = TILLED_SOIL;
        return true;
    }
    return false;
}

static void advance_tile_day(Tile *tile)
{
    if (tile->watered && tile->crop.species != CROP_NONE && tile->crop.growth_days < INT_MAX) {
        tile->crop.growth_days += 1;
    }
    tile->watered = false;
}

void advance_field_day(Tile *map, size_t tile_count)
{
    for (size_t i = 0; i < tile_count; i++) {
        advance_tile_day(&map[i]);
    }
}
