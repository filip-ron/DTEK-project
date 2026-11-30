#include <stdbool.h>
#include "graphics.h"
#include "game.h"
#include "game_controller.h"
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

// Render and display the current game state
static void render_frame(const GameState *state, const Level *level) {
    
    graphics_render(state);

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

    const Level *current_level = level_get(0);

    // Load the initial level
    if (!level_load(&state, current_level)) {
        while(1) {}
    }
    
    state.status = GAME_MENU;

    // Initialize hardware
    graphics_init();
    input_init();

    // Display initial menu
    render_frame(&state, current_level);

    // Start game timer
    timer_init();

    while (1) {

        // Wait for next game tick
        if (!timer_consume_tick()) {
            continue;
        }

        // Read input
        input_update();

        // Handle menu, restart and pause
        game_update_controls(&state, current_level);

        // Update gameplay
        game_update(&state, current_level, input_jump_held());

        // Render updated state
        render_frame(&state, current_level);
    }

    return 0;
}