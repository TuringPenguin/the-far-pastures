#include "camera_movement.h"
#include <math.h>

static Vector2 normalize(Vector2 vector)
{
    if (vector.x == 0 && vector.y == 0) {
        return (Vector2){ .x = 0, .y = 0 };
    }
    const float magnitude = sqrtf(vector.x * vector.x + vector.y * vector.y);
    return (Vector2){
        .x = vector.x / magnitude,
        .y = vector.y / magnitude
    };
}

void update_camera(CameraState *camera, Vector2 input, float delta_time)
{
    const Vector2 direction = normalize(input);
    camera->x += direction.x * camera->speed * delta_time;
    camera->y += direction.y * camera->speed * delta_time;
}
