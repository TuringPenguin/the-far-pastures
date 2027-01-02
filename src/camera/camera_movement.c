#include "camera_movement.h"
#include "meadow_view.h"
#include <math.h>

static float follow_axis(float target, int viewport, int world)
{
    const float centered = target - viewport * 0.5f;
    return fmaxf(0, fminf(centered, world - viewport));
}

CameraState follow_player(const Player *player)
{
    return (CameraState){
        .x = follow_axis(player->x, SCREEN_WIDTH, WORLD_WIDTH),
        .y = follow_axis(player->y, FIELD_HEIGHT, WORLD_HEIGHT)
    };
}
