#include "player.h"
#include <math.h>

void update_player(Player *player, Vector2 input, float delta_time)
{
    const Vector2 movement = normalize(input);
    const float distance = player->speed * delta_time;
    player->x += distance * movement.x;
    player->y += distance * movement.y;

    // Face horizontally on diagonals and keep the last facing while idle.
    if (input.x > 0) {
        player->direction = RIGHT;
    } else if (input.x < 0) {
        player->direction = LEFT;
    } else if (input.y < 0) {
        player->direction = UP;
    } else if (input.y > 0) {
        player->direction = DOWN;
    }
}

void keep_player_in_field(Player *player, int world_width, int world_height)
{
    const float half_width = PLAYER_WIDTH * 0.5f;
    player->x = fmaxf(half_width, fminf(player->x, world_width - half_width));
    player->y = fmaxf(PLAYER_HEIGHT, fminf(player->y, world_height - 1));
}
