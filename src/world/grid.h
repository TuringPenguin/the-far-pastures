#ifndef WORLD_GRID_H
#define WORLD_GRID_H

#include <stdbool.h>

typedef struct {
    int first;
    int end;  // Exclusive
} TileRange;

typedef struct {
    int column;
    int row;
} TilePosition;

TileRange visible_tiles(int camera, int screen_size, int tile_size, int tile_count);
bool screen_to_tile(int mouse_x, int mouse_y, int camera_x, int camera_y,
                    int tile_width, int tile_height, int map_width, int map_height,
                    TilePosition *result);

#endif
