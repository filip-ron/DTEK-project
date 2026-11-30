#include <stdbool.h>
#include "graphics.h"
#include "game.h"
#include "timer.h"
#include "input.h"
#include "level.h"


void handle_exception(void) {
    while (1) {}
}


void handle_interrupt(unsigned int cause) {
    if (cause == TIMER_IRQ_CAUSE) {
        timer_handle_interrupt();
    }
}


// Handle game controls
static void update_controls(GameState *state, const Level *level) {

    // Return to menu
    if (input_switch_changed(SWITCH_MENU)) {
        if (level_load(state, level)) {
            state->status = GAME_MENU;
        }
    }

    // Start game
    else if (input_switch_changed(SWITCH_START) &&
             state->status == GAME_MENU) {

        if (level_load(state, level)) {
            state->status = GAME_RUNNING;
        }
    }

    // Restart level
    else if (input_switch_changed(SWITCH_RESTART) &&
             state->status != GAME_MENU) {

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
static void update_gameplay(GameState *state, const Level *level) {

    if (state->status != GAME_RUNNING) {
        return;
    }

    // Temporary movement simulation
    state->player.x++;

    // Camera follows player
    state->camera_x = state->player.x - PLAYER_SCREEN_X;

    // Check level completion
    if (state->player.x >= level->finish_x) {
        state->status = GAME_WON;
    }
}


// Render current frame
static void render_frame(const GameState *state, const Level *level) {

    graphics_render(state);

    // Display progress outside the main menu
    if (state->status == GAME_RUNNING ||
        state->status == GAME_PAUSED ||
        state->status == GAME_OVER ||
        state->status == GAME_WON) {

        int progress = level_get_progress(state, level);

        graphics_draw_progress(progress);
    }

    graphics_swap_buffers();
}


int main(void) {

    GameState state;

    // Select first level
    const Level *current_level = level_get(0);

    // Initialize level
    if (!level_load(&state, current_level)) {
        while (1) {}
    }

    // Start in menu
    state.status = GAME_MENU;

    // Initialize hardware
    graphics_init();
    input_init();

    // Display initial frame
    render_frame(&state, current_level);

    timer_init();

    // Main game loop
    while (1) {

        if (!timer_consume_tick()) {
            continue;
        }

        input_update();

        update_controls(&state, current_level);

        update_gameplay(&state, current_level);

        render_frame(&state, current_level);
    }

    return 0;
}