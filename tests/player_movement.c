#include "player/player.h"
#include <math.h>
#include <stdio.h>

int main(void)
{
    const int rates[] = {60, 144};
    // From (100, 100), 50 ms at 160 px/s covers 8 px, including on diagonals.
    const struct {
        Vector2 input;
        Vector2 expected;
        FacingDirection facing;
    } cases[] = {
        {{ 1,  0}, {108, 100}, RIGHT},
        {{-1,  0}, { 92, 100}, LEFT},
        {{ 0, -1}, {100,  92}, UP},
        {{ 0,  1}, {100, 108}, DOWN},
        {{ 1, -1}, {105.65685f,  94.34315f}, RIGHT},
        {{ 1,  1}, {105.65685f, 105.65685f}, RIGHT},
        {{-1, -1}, { 94.34315f,  94.34315f}, LEFT},
        {{-1,  1}, { 94.34315f, 105.65685f}, LEFT},
    };
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        const Vector2 input = cases[i].input;
        const Vector2 expected = cases[i].expected;
        Player player = { .x = 100, .y = 100, .speed = 160,
                          .direction = cases[i].facing == UP ? DOWN : UP };
        update_player(&player, input, 0.05f);
        if (!(fabsf(player.x - expected.x) < 0.001f &&
              fabsf(player.y - expected.y) < 0.001f &&
              player.direction == cases[i].facing)) {
            fprintf(stderr, "Input (%g, %g): expected (%g, %g) facing %d, got (%g, %g) facing %d\n",
                    input.x, input.y, expected.x, expected.y, cases[i].facing,
                    player.x, player.y, player.direction);
            return 1;
        }

        const Player stopped = player;
        update_player(&player, (Vector2){0, 0}, 0.05f);
        if (player.x != stopped.x || player.y != stopped.y || player.direction != stopped.direction) {
            fprintf(stderr, "Releasing (%g, %g) changed position or facing\n", input.x, input.y);
            return 1;
        }

        // One second from the spawn should cover twenty of the 50 ms steps above.
        for (size_t j = 0; j < sizeof rates / sizeof rates[0]; j++) {
            const int fps = rates[j];
            Player walker = { .x = 400, .y = 272, .speed = 160 };
            for (int frame = 0; frame < fps; frame++) {
                update_player(&walker, input, 1.0f / fps);
            }
            const float x = 400 + 20 * (expected.x - 100);
            const float y = 272 + 20 * (expected.y - 100);
            if (!(fabsf(walker.x - x) < 0.01f && fabsf(walker.y - y) < 0.01f)) {
                fprintf(stderr, "At %d FPS: expected (%g, %g), got (%g, %g)\n", fps, x, y, walker.x, walker.y);
                return 1;
            }
        }
    }

    // A second at 150 px/s in a 3:4 direction should give 90 px right and 120 px down.
    for (size_t i = 0; i < sizeof rates / sizeof rates[0]; i++) {
        Player player = { .speed = 150 };
        const int fps = rates[i];
        for (int frame = 0; frame < fps; frame++) {
            update_player(&player, (Vector2){3, 4}, 1.0f / fps);
        }
        if (!(fabsf(player.x - 90) < 0.01f && fabsf(player.y - 120) < 0.01f)) {
            fprintf(stderr, "At %d FPS: expected (90, 120), got (%g, %g)\n", fps, player.x, player.y);
            return 1;
        }
    }
    Player edge = { .x = 12, .y = 30, .speed = 160 };
    update_player(&edge, (Vector2){-1, -1}, 0.1f);
    keep_player_in_field(&edge, 3200, 3200);
    if (edge.x != 10 || edge.y != 28) {
        fprintf(stderr, "Expected the entire player visible at the northwest corner\n");
        return 1;
    }
    edge.x = 3188;
    edge.y = 3196;
    update_player(&edge, (Vector2){1, 1}, 0.1f);
    keep_player_in_field(&edge, 3200, 3200);
    if (edge.x != 3190 || edge.y != 3199) {
        fprintf(stderr, "Expected feet inside the final field tile\n");
        return 1;
    }
    update_player(&edge, (Vector2){-1, 0}, 0.05f);
    keep_player_in_field(&edge, 3200, 3200);
    if (edge.x != 3182 || edge.y != 3199) {
        fprintf(stderr, "Expected immediate movement back from the east boundary\n");
        return 1;
    }
    return 0;
}
