#include "camera/camera_movement.h"
#include <math.h>
#include <stdio.h>

int main(void)
{
    // Expected displacement in pixels after one second at 240 px/s.
    const float diagonal = 169.70563f;
    const struct {
        Vector2 input;
        Vector2 expected;
    } cases[] = {
        {{ 0,  0}, {   0,    0}},
        {{ 1,  0}, { 240,    0}},
        {{-1,  0}, {-240,    0}},
        {{ 0,  1}, {   0,  240}},
        {{ 0, -1}, {   0, -240}},
        {{ 1,  1}, { diagonal,  diagonal}},
        {{ 1, -1}, { diagonal, -diagonal}},
        {{-1,  1}, {-diagonal,  diagonal}},
        {{-1, -1}, {-diagonal, -diagonal}},
        {{ 3,  4}, {144, 192}},
    };
    const int rates[] = {60, 144};
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        for (size_t j = 0; j < sizeof rates / sizeof rates[0]; j++) {
            const int fps = rates[j];
            CameraState camera = { .speed = 240.0f };
            for (int frame = 0; frame < fps; frame++) {
                update_camera(&camera, cases[i].input, 1.0f / fps);
            }
            const Vector2 expected = cases[i].expected;
            if (!(fabsf(camera.x - expected.x) <= 0.01f &&
                  fabsf(camera.y - expected.y) <= 0.01f)) {
                fprintf(stderr, "Input (%g, %g) at %d FPS: expected (%g, %g) px, got (%g, %g) px\n",
                        cases[i].input.x, cases[i].input.y, fps, expected.x, expected.y,
                        camera.x, camera.y);
                return 1;
            }
        }
    }
    return 0;
}
