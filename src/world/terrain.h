#ifndef WORLD_TERRAIN_H
#define WORLD_TERRAIN_H

#include <stdbool.h>
#include <stddef.h>
#include "grid.h"

typedef enum {
    GRASS = 0,
    WATER,
    TILLED_SOIL
} TerrainType;

typedef enum {
    CROP_NONE = 0,
    CROP_CARROT
} CropType;

typedef struct {
    CropType species;
    int growth_days;
} Crop;

typedef struct {
    TerrainType terrain;
    bool watered;
    Crop crop;
} Tile;

// The caller must validate both coordinates before flattening the position.
static inline size_t tile_index(TilePosition position, int map_width)
{
    return (size_t)position.row * (size_t)map_width + (size_t)position.column;
}

bool till_tile(Tile *map, int width, int height, TilePosition target);
void advance_field_day(Tile *map, size_t tile_count);

#endif
