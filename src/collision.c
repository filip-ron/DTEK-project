#include "collision.h"
#include "config.h"

// Check if two rectangles overlap
static bool overlap(
    int ax, int ay, int aw, int ah,
    int bx, int by, int bw, int bh
) {
    return ax < bx + bw &&
           ax + aw > bx &&
           ay < by + bh &&
           ay + ah > by;
}

// Check collision between player and triangle
static bool collision_triangle(
    const Player *player,
    const Spike *spike
) {
    if (spike->width <= 0 || spike->height <= 0) {
        return false;
    }

    // Check the bounding box first
    if (!overlap(
        player->x, player->y,
        player->width, player->height,
        spike->x, spike->y,
        spike->width, spike->height
    )) {
        return false;
    }

    // Handle triangles with a height of one pixel
    if (spike->height == 1) {
        return true;
    }

    // Check each row of the triangle
    for (int dy = 0; dy < spike->height; dy++) {

        int row_y = spike->y + dy;

        // Skip rows outside the player
        if (row_y < player->y ||
            row_y >= player->y + player->height) {
            continue;
        }

        int distance_from_tip = spike->upside_down
            ? spike->height - 1 - dy
            : dy;

        int row_width = 1 +
            ((spike->width - 1) * distance_from_tip)
            / (spike->height - 1);

        int offset_x = (spike->width - row_width) / 2;

        int row_x = spike->x + offset_x;

        // Check horizontal overlap
        if (player->x < row_x + row_width &&
            player->x + player->width > row_x) {
            return true;
        }
    }

    return false;
}

// Check collision with the ground
static void collision_ground(Player *player) {

    if (player->y + player->height >= GROUND_Y) {
        player->y = GROUND_Y - player->height;
        player->velocity_y = 0;
        player->grounded = true;
    }
}

// Check collision with blocks
static void collision_blocks(
    GameState *state, int previous_y
) {
    Player *player = &state->player;

    for (int i = 0; i < state->block_count; i++) {

        const Block *block = &state->blocks[i];

         if (block->width <= 0 || block->height <= 0) {
            continue;
        }

        // Check horizontal overlap
        bool horizontal_overlap =
            player->x < block->x + block->width &&
            player->x + player->width > block->x;

        if(!horizontal_overlap) {
            continue;
        }


        // Landing on top of a block
        if (player->velocity_y >= 0 &&
            previous_y + player->height <= block->y &&
            player->y + player->height >= block->y) {

            player->y = block->y - player->height;
            player->velocity_y = 0;
            player->grounded = true;

            continue;
        } 

        // Check side and underside collisions
        if (overlap(
            player->x, player->y,
            player->width, player->height,
            block->x, block->y,
            block->width, block->height
        )) {
            state->status = GAME_OVER;
            return;
        }
    }
}

// Check collision with spikes
static void collision_spikes(GameState *state) {

    for (int i = 0; i < state->spike_count; i++) {

        if (collision_triangle(
            &state->player,
            &state->spikes[i]
        )) {
            state->status = GAME_OVER;
            return;
        }
    }
}
// Update all collisions
void collision_update(
    GameState *state, int previous_y
) {
    state->player.grounded = false;

    collision_blocks(state, previous_y);

    if (state->status == GAME_OVER) {
        return;
    }

    collision_ground(&state->player);
    collision_spikes(state);
}