
#include <stdbool.h>
#include "graphics.h"
#include "game.h"
#include "timer.h"
#include "input.h"

void handle_exception(void) {
    while (1) {}
}

void handle_interrupt(unsigned int cause) {
    if (cause == TIMER_IRQ_CAUSE) {
        timer_handle_interrupt();
    }
}

// Reset player and camera positions
static void reset_simulation(GameState *state) {
    state->player.x = PLAYER_START_X;
    state->player.y = PLAYER_START_Y;

    state->camera_x = state->player.x - PLAYER_SCREEN_X;
}

int main(void) {
    GameState state;

    // Initialize player 
    state.player.width = PLAYER_WIDTH;
    state.player.height = PLAYER_HEIGHT;
    

    // Initialize spikes
    state.spike_count = 5;
    
    state.spikes[0] = (Spike){180, 175, 25, 25, false};
    state.spikes[1] = (Spike){300, 175, 25, 25, false};
    state.spikes[2] = (Spike){325, 175, 25, 25, false};
    state.spikes[3] = (Spike){550, 175, 25, 25, false};
    state.spikes[4] = (Spike){750, 175, 25, 25, false};

    // Initialize blocks
    state.block_count = 3;
    
    state.blocks[0] = (Block){420, 170, 30, 30};
    state.blocks[1] = (Block){620, 150, 50, 50};
    state.blocks[2] = (Block){850, 170, 30, 30};

    // Initialize player and camera positions
    reset_simulation(&state);

    // Start in menu
    state.status = GAME_MENU;

    // Initialize VGA graphics
    graphics_init();

    graphics_render(&state);
    graphics_swap_buffers();



    // Initialize input and timer
    input_init();
    timer_init();

    while (1) {
    // Wait until a timer tick is available
    if (!timer_consume_tick()) {
        continue;
    }

    // Update input states
    input_update();

    // Return to menu
    if (input_switch_changed(SWITCH_MENU)) {
        reset_simulation(&state);
        state.status = GAME_MENU;
    }

    // Start game from menu
    else if (input_switch_changed(SWITCH_START) && state.status == GAME_MENU) {

        reset_simulation(&state);
        state.status = GAME_RUNNING;
    } 

    // Restart current level
    else if (input_switch_changed(SWITCH_RESTART) && state.status != GAME_MENU) {

        reset_simulation(&state);
        state.status = GAME_RUNNING;
    }

    // Toggle pause/resume

    else if (input_switch_changed(SWITCH_PAUSE)) {
        if (state.status == GAME_RUNNING) {
            state.status = GAME_PAUSED;
        }
        else if (state.status == GAME_PAUSED) {
            state.status = GAME_RUNNING;
        }
    }

    // Only update gameplay when running
    if (state.status == GAME_RUNNING) {
      
        // Temporary movement simulation
        state.player.x++;

        // Update camera position
        state.camera_x = state.player.x - PLAYER_SCREEN_X;

        // Restart scrolling simulation

        if( state.camera_x >= 900) {
            reset_simulation(&state);
        }
    }
       // Render current game state
        graphics_render(&state);
        graphics_swap_buffers();
}

    return 0;
}
