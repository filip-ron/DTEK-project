/*
 * game.c
 * Author: Filip Rönström & Edward Åsbrink
 * 
 *
 * Handles game state transitions, gameplay updates,
 * level selection and game controls.
 */

#include "game_controller.h"
#include "player.h"
#include "collision.h"
#include "input.h"

// Load the default level and initialize the game in the menu state.
bool game_init(GameState *state) {
   
    const Level *level = level_get(0);

    if(!level_load(state, level)) {
        return false;
    }

    state->selected_level_index = input_get_level_index();
    state->active_level_index = 0;
    state->status = GAME_MENU;

    state->attempt_count = 0;
    state->attempt_ticks = 0;

    return true;
}


/*
 * Handles state transitions triggered by switch changes.
 * Returning to the menu has the highest priority, followed
 * by menu-specific controls, restarting and pausing.
 *
 * Level selection is only available in the menu.
 * Restarting always reloads the currently active level.
 */
void game_update_controls(GameState *state) {

    // Return to menu
    if (input_switch_changed(SWITCH_MENU)) {

        const Level *level = level_get(state->active_level_index);

        if (level_load(state, level)) {
            state->status = GAME_MENU;
        }

        state->selected_level_index = input_get_level_index();

        state->attempt_count = 0;
        state->attempt_ticks = 0;

        return;
    }

    // Menu Controls
    if (state->status == GAME_MENU) {

        state->selected_level_index = input_get_level_index();

        if (input_switch_changed(SWITCH_START)) {
            const Level *level = level_get(state->selected_level_index);

            if (level_load(state, level)) {

                // Lock the selected level as the active level after successful loading.
                state->active_level_index = state-> selected_level_index;

                state->status = GAME_RUNNING;

                state->attempt_count = 1;
                state->attempt_ticks = 0;
            }
        }
        return;
    }


    // Restart level
    if (input_switch_changed(SWITCH_RESTART) && state->status != GAME_MENU) {
       
        const Level *level = level_get(state->active_level_index);

        if (level_load(state, level)) {
            state->status = GAME_RUNNING;

            state->attempt_ticks = 0;
        }
    }

    // Pause or resume
    else if (input_switch_changed(SWITCH_PAUSE)) {
        
        if (state->status == GAME_RUNNING) {
            state->status = GAME_PAUSED;
        }

        else if (state->status == GAME_PAUSED) {
            state->status = GAME_RUNNING;
        }
    }

}

/*
 * Advances the player's visual rotation during airborne movement.
 * Each transition from grounded to airborne initiates a half-rotation.
 * The rotation is completed upon landing to ensure an aligned sprite.
 *
 * Rotation does not affect the player's collision hitbox.
 */
static void game_update_rotation(Player *player, bool was_grounded) {

    // Start a new half-rotation when the player becomes airborne.
    if (was_grounded && !player->grounded) {
        
        player->rotation_target = (player->rotation_step + PLAYER_ROTATION_HALF) % PLAYER_ROTATION_STEPS;
    }

    // Player is airborne
    if (!player->grounded) {

        // Calculate the remaining forward rotation, accounting for wraparound.
        int remaining = (player->rotation_target - player->rotation_step + PLAYER_ROTATION_STEPS) % PLAYER_ROTATION_STEPS;

        if (remaining > 0) {

            int advance = PLAYER_ROTATION_SPEED;

            // Prevent the rotation from overshooting its target.
            if (advance > remaining) {
                advance = remaining;
            }

            player->rotation_step = (player->rotation_step + advance) % PLAYER_ROTATION_STEPS;
        }
    } else {

        // Complete the half-rotation upon landing
        player->rotation_step = player->rotation_target;
    }
}

    /*
    * Performs one gameplay update.
    * Movement is updated before collision resolution, followed
    * by camera positioning, visual rotation and completion checks.
    * Gameplay remains frozen outside the running state.
    */
    void game_update(GameState *state, bool jump) {

        // Only update when game is running
        if (state->status != GAME_RUNNING) {
            return;
        }

        // Advance the attempt display timer until its fade has completed.
        if (state->attempt_ticks < ATTEMPT_TOTAL_TICKS) {
            state->attempt_ticks++;
        }

        const Level *level = level_get(state->active_level_index);

        if (level == 0) {
            state->status = GAME_MENU;
            return;
        }

        // Preserve the previous position and grounded state for
        // collision resolution and rotation updates.
        int previous_y = state->player.y;
        bool was_grounded = state->player.grounded;

        // Update movement and physics
        player_update(&state->player, jump);

        // Resolve collisions
        collision_update(state, previous_y);

        // Keep the player at a fixed horizontal screen position
        // by moving the camera with the player
        state->camera_x = state->player.x - PLAYER_SCREEN_X;

        // Death takes priority over level completion.
        // Increment the attempt counter once before gameplay stops.
        if (state->status == GAME_OVER) {
            state->attempt_count++;
            return;
        }

        // Update graphical rotation
        game_update_rotation(&state->player, was_grounded);

        // Check level completion
        if (state->player.x >= level->finish_x) {
            state->status = GAME_WON;
        }
    }