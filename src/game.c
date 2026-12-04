#include "game_controller.h"
#include "player.h"
#include "collision.h"
#include "input.h"

// Initialize game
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


// Handle menu, restart and pause controls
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

static void game_update_rotation(Player *player, bool was_grounded) {

    // Player has just initialized jump
    if (was_grounded && !player->grounded) {
        
        player->rotation_target = (player->rotation_step + PLAYER_ROTATION_HALF) % PLAYER_ROTATION_STEPS;
    }

    // Player is airborne
    if (!player->grounded) {

        int remaining = (player->rotation_target - player->rotation_step + PLAYER_ROTATION_STEPS) % PLAYER_ROTATION_STEPS;

        if (remaining > 0) {

            int advance = PLAYER_ROTATION_SPEED;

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

// Update gameplay
    void game_update(GameState *state, bool jump) {

        // Only update when game is running
        if (state->status != GAME_RUNNING) {
            return;
        }

        if (state->attempt_ticks < ATTEMPT_TOTAL_TICKS) {
            state->attempt_ticks++;
        }

        const Level *level = level_get(state->active_level_index);

        if (level == 0) {
            state->status = GAME_MENU;
            return;
        }

        // Save previous vertical positions
        int previous_y = state->player.y;
        bool was_grounded = state->player.grounded;

        // Update movement and physics
        player_update(&state->player, jump);

        // Resolve collisions
        collision_update(state, previous_y);

        // Update camera position
        state->camera_x = state->player.x - PLAYER_SCREEN_X;

        // Death takes prio over victory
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