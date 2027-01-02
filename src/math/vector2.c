#include "vector2.h"
#include <math.h>

Vector2 normalize(Vector2 vector)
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
