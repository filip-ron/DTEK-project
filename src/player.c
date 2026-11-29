#include "player.h"
#include "config.h"

void player_init(Player *player) {
    player->x = PLAYER_X;
    player->y = GROUND_Y - PLAYER_HEIGHT;
    player->width = PLAYER_WIDTH;
    player->height = PLAYER_HEIGHT;
    player->velocity_y = 0;
    player->grounded = true;
}

void player_update(Player *player, bool jump) {

    // Jump if the player is standing on a surface
    if (jump && player->grounded) {
        player->velocity_y = JUMP_VELOCITY;
        player->grounded = false;
    }

    // Apply gravity
    player->velocity_y += GRAVITY;

    // Limit falling speed
    if (player->velocity_y > MAX_FALL_SPEED) {
        player->velocity_y = MAX_FALL_SPEED;
    }

    // Update vertical position
    player->y += player->velocity_y;
}