#ifndef CAMERA_MOVEMENT_H
#define CAMERA_MOVEMENT_H

#include "player/player.h"

typedef struct {
    float x;
    float y;
} CameraState;

// World position of the top-left corner of the field viewport.
CameraState follow_player(const Player *player);

#endif
