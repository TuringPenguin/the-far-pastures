#ifndef MATH_VECTOR2_H
#define MATH_VECTOR2_H

typedef struct {
    float x;
    float y;
} Vector2;

// Return a unit vector in the same direction, or zero for zero input.
Vector2 normalize(Vector2 vector);

#endif
