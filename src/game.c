#include "game_controller.h"
#include "player.h"
#include "collision.h"
#include "input.h"

// Handle menu, restart and pause controls
void game_update_controls(GameState *state, const Level *level) {

    // Return to menu
    if (input_switch_changed(SWITCH_MENU)) {

        if (level_load(state, level)) {
            state->status = GAME_MENU;
        }
    }

    // Start game
   else if (input_switch_changed(SWITCH_START) && state->status == GAME_MENU) {
        if (level_load(state, level)) {
            state->status = GAME_RUNNING;
        }
    }

    // Restart game
    else if (input_switch_changed(SWITCH_RESTART) && state->status != GAME_MENU) {
        if (level_load(state, level)) {
            state->status = GAME_RUNNING;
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

// Update gameplay
    void game_update(GameState *state, const Level *level, bool jump) {

        // Only update when game is running
        if (state->status != GAME_RUNNING) {
            return;
        }

        // Save previous vertical positions
        int previous_y = state->player.y;

        // Update movement and physics
        player_update(&state->player, jump);

        // Resolve collisions
        collision_update(state, previous_y);

        // Update camera position
        state->camera_x = state->player.x - PLAYER_SCREEN_X;

        // Death takes prio over victory
        if (state->status == GAME_OVER) {
            return;
        }

        // Check level completion
        if (state->player.x >= level->finish_x) {
            state->status = GAME_WON;
        }
    }