
#include <stdbool.h>
#include "graphics.h"
#include "game.h"
#include "timer.h"

void handle_exception(void) {
    while (1) {}
}

void handle_interrupt(unsigned int cause) {
    if (cause == TIMER_IRQ_CAUSE) {
        timer_handle_interrupt();
    }
}

int main(void) {
    GameState state;

    // Player
    state.player.x = PLAYER_START_X;
    state.player.y = PLAYER_START_Y;
    state.player.width = PLAYER_WIDTH;
    state.player.height = PLAYER_HEIGHT;
    

    // Spikes
    state.spike_count = 5;
    
    state.spikes[0] = (Spike){180, 175, 25, 25, false};
    state.spikes[1] = (Spike){300, 175, 25, 25, false};
    state.spikes[2] = (Spike){325, 175, 25, 25, false};
    state.spikes[3] = (Spike){550, 175, 25, 25, false};
    state.spikes[4] = (Spike){750, 175, 25, 25, false};

    // Blocks
    state.block_count = 3;
    
    state.blocks[0] = (Block){420, 170, 30, 30};
    state.blocks[1] = (Block){620, 150, 50, 50};
    state.blocks[2] = (Block){850, 170, 30, 30};

    // Gamestate
    state.camera_x = state.player.x - PLAYER_SCREEN_X;
    state.status = GAME_RUNNING;

    // Initialize VGA graphics
    graphics_init();

    // Render initial frame
    graphics_render(&state);
    graphics_swap_buffers();

    // Initialize hardware timer
    timer_init();

    while (1) {
    // Wait until a timer tick is available
    if (!timer_consume_tick()) {
        continue;
    }
 
    // Move the player forward in world coordinates
    state.player.x++;

    // Update camera position
    state.camera_x = state.player.x - PLAYER_SCREEN_X;

    // Restart the simulation
    if (state.camera_x >= 900) {
        state.player.x = PLAYER_START_X;
        state.camera_x = state.player.x - PLAYER_SCREEN_X;
    }

       // Render updated game state
        graphics_render(&state);
        graphics_swap_buffers();
}

    return 0;
}
