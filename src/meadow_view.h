#ifndef MEADOW_VIEW_H
#define MEADOW_VIEW_H

#include <stdbool.h>
#include "world/grid.h"

enum {
    MAP_WIDTH = 100, MAP_HEIGHT = 100,
    TILE_WIDTH = 32, TILE_HEIGHT = 32,
    WORLD_WIDTH = MAP_WIDTH * TILE_WIDTH,
    WORLD_HEIGHT = MAP_HEIGHT * TILE_HEIGHT,
    SCREEN_WIDTH = 800, SCREEN_HEIGHT = 600,
    FIELD_HEIGHT = SCREEN_HEIGHT - 56
};

typedef struct {
    int camera_x, camera_y;
    bool has_selection;
    TilePosition selected;
} MeadowView;

// Picking and drawing must use the same pixel-aligned camera for this frame.
MeadowView meadow_view(float camera_x, float camera_y,
                       bool hovering, int mouse_x, int mouse_y);

#endif
