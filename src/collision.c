/*
 * collision.c
 * Author: Edward Åsbrink
 *
 * Handles collision detection and resolution between
 * the player, ground, blocks and triangular obstacles.
 */

#include "collision.h"
#include "config.h"

/*
 * Axis-aligned bounding box (AABB) overlap test.
 * Rectangles that only touch at their edges are not
 * considered overlapping.
 */
static bool overlap(
    int ax, int ay, int aw, int ah,
    int bx, int by, int bw, int bh
) {
    return ax < bx + bw &&
           ax + aw > bx &&
           ay < by + bh &&
           ay + ah > by;
}

/*
 * Detects collisions between the player's rectangular hitbox
 * and a triangular spike.
 *
 * A bounding box test first rejects distant obstacles.
 * If the bounding boxes overlap, individual triangle rows
 * are checked using the same geometry as the graphics renderer.
 */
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

        // Calculate the row's distance from the tip,
        // accounting for the spike's orientation.
        int distance_from_tip = spike->upside_down
            ? spike->height - 1 - dy
            : dy;

        // Reconstruct the triangle's scanline using the same
        // width interpolation as graphics_draw_triangle().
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

/*
 * Resolves collisions between the player and rectangular blocks.
 * Landing on a block from above is permitted, while overlapping
 * its sides or underside causes a game over.
 */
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


        // Detect whether the player's bottom edge has reached or
        // crossed the block's top edge while moving downward.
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

/*
 * Resolves collisions in order: blocks, ground and spikes.
 * Stops immediately if a lethal block collision is detected.
 */
void collision_update(
    GameState *state, int previous_y
) {
    // Recalculate grounded state each tick so the player
    // becomes airborne when moving off a platform.
    state->player.grounded = false;

    collision_blocks(state, previous_y);

    if (state->status == GAME_OVER) {
        return;
    }

    collision_ground(&state->player);
    collision_spikes(state);
}