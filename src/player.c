/*
 * player.c
 * Primary author: Edward Åsbrink
 * Additional contributions: Filip Rönström
 * (initialization of visual rotation).
 *
 * Handles player initialization, movement, jumping and gravity.
 */

#include "player.h"
#include "config.h"

void player_init(Player *player, int x, int y) {
    player->x = x;
    player->y = y;

    player->width = PLAYER_WIDTH;
    player->height = PLAYER_HEIGHT;

    player->velocity_y = 0;

    // The player starts grounded if its bottom edge touches the ground.
    player->grounded = 
    (player->y + player->height == GROUND_Y);

    // Reset visual rotation to the upright orientation.
    player->rotation_step = 0;
    player->rotation_target = 0;
}

/*
 * Updates the player's position and velocity for one game tick.
 * Horizontal movement is constant, while vertical movement
 * is determined by jumping and gravity.
 * Collision resolution is handled separately.
 */
void player_update(Player *player, bool jump) {


    // Automatic horizontal movement
    player->x += SCROLL_SPEED;

    // Jump if the player is standing on a surface
    if (jump && player->grounded) {
        player->velocity_y = JUMP_VELOCITY;
        player->grounded = false;
    }

    // Positive vertical velocity moves the player downward.
    player->velocity_y += GRAVITY;

    // Limit falling speed
    if (player->velocity_y > MAX_FALL_SPEED) {
        player->velocity_y = MAX_FALL_SPEED;
    }

    // Update vertical position
    player->y += player->velocity_y;
}