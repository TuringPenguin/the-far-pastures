#include "camera/camera_movement.h"
#include "meadow_view.h"
#include <stdio.h>

int main(void)
{
    // The 56 px toolbar leaves an 800 x 544 viewport on the 3200 x 3200 field.
    const struct {
        Vector2 feet;
        Vector2 camera;
    } cases[] = {
        {{  10,   28}, {   0,    0}},
        {{ 400,  272}, {   0,    0}},
        {{ 401,  273}, {   1,    1}},
        {{ 439.5f, 297.25f}, {39.5f, 25.25f}},
        {{ 200, 1400}, {   0, 1128}},
        {{1600,  100}, {1200,    0}},
        {{2799, 2927}, {2399, 2655}},
        {{2800, 2928}, {2400, 2656}},
        {{3100, 1200}, {2400,  928}},
        {{1000, 3050}, { 600, 2656}},
        {{3190, 3199}, {2400, 2656}}
    };
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        const Player player = { .x = cases[i].feet.x, .y = cases[i].feet.y };
        const CameraState camera = follow_player(&player);
        if (camera.x != cases[i].camera.x || camera.y != cases[i].camera.y) {
            fprintf(stderr, "Feet (%g, %g): expected camera (%g, %g), got (%g, %g)\n",
                    player.x, player.y, cases[i].camera.x, cases[i].camera.y, camera.x, camera.y);
            return 1;
        }
    }

    // Cross the follow limit. Of 16 px walked, 4 scroll the view and 12 move the feet onscreen.
    Player player = { .x = 2796, .y = 2928, .speed = 160 };
    update_player(&player, (Vector2){1, 0}, 0.1f);
    keep_player_in_field(&player, WORLD_WIDTH, WORLD_HEIGHT);
    const CameraState camera = follow_player(&player);
    const MeadowView view = meadow_view(camera.x, camera.y, true, 799, 543);
    if (player.x - view.camera_x != 412 || !view.has_selection ||
        view.selected.column != 99 || view.selected.row != 99) {
        fprintf(stderr, "Expected feet at screen x=412 and the final tile under (799, 543)\n");
        return 1;
    }
    return 0;
}
