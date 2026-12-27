#include "meadow_view.h"
#include <math.h>

MeadowView meadow_view(float camera_x, float camera_y,
                       bool hovering, int mouse_x, int mouse_y)
{
    MeadowView view = {
        .camera_x = (int)roundf(camera_x),
        .camera_y = (int)roundf(camera_y)
    };
    view.has_selection = hovering &&
        screen_to_tile(mouse_x, mouse_y, view.camera_x, view.camera_y,
                       TILE_WIDTH, TILE_HEIGHT, MAP_WIDTH, MAP_HEIGHT, &view.selected);
    return view;
}
