#ifndef CAMERA_MOVEMENT_H
#define CAMERA_MOVEMENT_H

typedef struct {
    float x;
    float y;
} Vector2;

typedef struct {
    float x;
    float y;
    float speed;
} CameraState;

void update_camera(CameraState *camera, Vector2 input, float delta_time);

#endif
