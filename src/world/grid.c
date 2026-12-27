#include "grid.h"

TileRange visible_tiles(int camera, int screen_size, int tile_size, int tile_count)
{
    const int map_size = tile_count * tile_size;
    const int first_pixel = camera < 0 ? 0 : camera;
    int end_pixel = camera + screen_size;
    if (end_pixel > map_size) {
        end_pixel = map_size;
    }
    if (first_pixel >= end_pixel) {
        return (TileRange){0, 0};
    }

    // Use the last visible pixel so a view ending on a tile edge stops there.
    return (TileRange){
        .first = first_pixel / tile_size,
        .end = (end_pixel - 1) / tile_size + 1
    };
}

bool screen_to_tile(int mouse_x, int mouse_y, int camera_x, int camera_y,
                    int tile_width, int tile_height, int map_width, int map_height,
                    TilePosition *result)
{
    const int world_x = mouse_x + camera_x;
    const int world_y = mouse_y + camera_y;

    if (world_x < 0 || world_y < 0 || world_x >= map_width * tile_width || world_y >= map_height * tile_height) {
        return false;
    }
    int column = world_x / tile_width;
    result->column = column;

    int row = world_y / tile_height;
    result->row = row;

    return true;
}
