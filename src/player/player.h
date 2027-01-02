#ifndef PLAYER_H
#define PLAYER_H

#include "math/vector2.h"

typedef enum { UP, DOWN, LEFT, RIGHT } FacingDirection;

enum { PLAYER_WIDTH = 20, PLAYER_HEIGHT = 28 };

typedef struct {
    // Bottom-center of the player's feet in world pixels.
    float x;
    float y;
    float speed; // Pixels per second.
    FacingDirection direction;
} Player;

// Input is right-positive and down-positive. Delta time is in seconds.
void update_player(Player *player, Vector2 input, float delta_time);

// Keep the whole placeholder visible and the feet on a valid world pixel.
void keep_player_in_field(Player *player, int world_width, int world_height);

#endif
