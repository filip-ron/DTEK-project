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
static void render_frame(const GameState *state) {
    
    graphics_render(state);

    if (state->status == GAME_RUNNING || 
        state->status == GAME_PAUSED || 
        state->status == GAME_OVER || 
        state->status == GAME_WON) {

        const Level *level = level_get(state->active_level_index);
        
        int progress = level_get_progress(state, level);

        graphics_draw_progress(progress);
        }

    graphics_swap_buffers();
}

int main(void) {
    
    GameState state;

    // Initialize hardware
    graphics_init();
    input_init();

    if (!game_init(&state)) {
        while(1){}
    }

    // Display initial menu
    render_frame(&state);

    // Start game timer
    timer_init();

    while (1) {

        // Wait for next game tick
        if (!timer_consume_tick()) {
            continue;
        }

        // Save the previous visual state
        GameStatus previous_status = state.status;
        int previous_selection = state.selected_level_index;

        // Read input
        input_update();

        // Handle menu, restart and pause
        game_update_controls(&state);

        // Update gameplay
        game_update(&state, input_jump_held());

        // Render only when necessary
        if (state.status == GAME_RUNNING ||
            state.status != previous_status ||
            state.selected_level_index != previous_selection) {
                render_frame(&state);
            }
        }

    return 0;
}