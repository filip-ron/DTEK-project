#include <assert.h>
#include <stdio.h>
#include "game_controller.h"
#include "input.h"

static const Level empty_level = {
    .spikes = 0,
    .spike_count = 0,
    .blocks = 0,
    .block_count = 0,
    .start_x = PLAYER_START_X,
    .start_y = PLAYER_START_Y,
    .finish_x = PLAYER_START_X + 200
};

static void reset_state(GameState *state) {

    assert(level_load(state, &empty_level));

    state->status = GAME_RUNNING;

    input_set_button(false);
    input_set_switches(0);
    input_init();
}

static void flick_switch(
    GameState *state,
    uint32_t switches
) {
    input_set_switches(switches);
    input_update();

    game_update_controls(state, &empty_level);
}

int main(void) {

    GameState state = {0};

    // Test 1: Automatic movement
    reset_state(&state);

    game_update(&state, &empty_level, false);

    assert(state.player.x == PLAYER_START_X + SCROLL_SPEED);

    // Test 2: Camera follows player
    assert(state.camera_x == SCROLL_SPEED);
    assert(state.player.x - state.camera_x == PLAYER_SCREEN_X);

    // Test 3: Grounded after normal movement
    assert(state.player.y == PLAYER_START_Y);
    assert(state.player.grounded);

    // Test 4: Jump
    game_update(&state, &empty_level, true);

    assert(state.player.y < PLAYER_START_Y);
    assert(!state.player.grounded);

    // Test 5: Pause
    flick_switch(&state, SWITCH_PAUSE);

    assert(state.status == GAME_PAUSED);

    int paused_x = state.player.x;
    int paused_y = state.player.y;

    game_update(&state, &empty_level, false);

    assert(state.player.x == paused_x);
    assert(state.player.y == paused_y);

    // Test 6: Resume
    flick_switch(&state, 0);

    assert(state.status == GAME_RUNNING);

    // Test 7: Restart
    flick_switch(&state, SWITCH_RESTART);

    assert(state.status == GAME_RUNNING);
    assert(state.player.x == PLAYER_START_X);
    assert(state.player.y == PLAYER_START_Y);
    assert(state.player.velocity_y == 0);
    assert(state.player.grounded);
    assert(state.camera_x == 0);

    // Test 8: Return to menu
    flick_switch(&state, SWITCH_RESTART | SWITCH_MENU);

    assert(state.status == GAME_MENU);

    // Test 9: Start from menu
    flick_switch(
        &state,
        SWITCH_RESTART | SWITCH_MENU | SWITCH_START
    );

    assert(state.status == GAME_RUNNING);

    // Test 10: Death from spike
    reset_state(&state);

    state.spike_count = 1;

    state.spikes[0] = (Spike){
        .x = PLAYER_START_X + SCROLL_SPEED,
        .y = GROUND_Y - 25,
        .width = 25,
        .height = 25
    };

    game_update(&state, &empty_level, false);

    assert(state.status == GAME_OVER);

    // Test 11: No movement after death
    int dead_x = state.player.x;

    game_update(&state, &empty_level, true);

    assert(state.player.x == dead_x);

    // Test 12: Restart after death
    flick_switch(&state, SWITCH_RESTART);

    assert(state.status == GAME_RUNNING);
    assert(state.spike_count == 0);

    // Test 13: Level completion
    reset_state(&state);

    state.player.x = empty_level.finish_x - 1;

    game_update(&state, &empty_level, false);

    assert(state.status == GAME_WON);
    assert(level_get_progress(&state, &empty_level) == 100);

    // Test 14: No movement after victory
    int won_x = state.player.x;

    game_update(&state, &empty_level, false);

    assert(state.player.x == won_x);

    // Test 15: Death takes priority over victory
    reset_state(&state);

    state.player.x = empty_level.finish_x - 1;

    state.spike_count = 1;

    state.spikes[0] = (Spike){
        .x = empty_level.finish_x,
        .y = GROUND_Y - 25,
        .width = 25,
        .height = 25
    };

    game_update(&state, &empty_level, false);

    assert(state.status == GAME_OVER);

    // Test 16: Holding jump causes repeated jumps
    reset_state(&state);

    int jump_count = 0;

    for (int i = 0; i < 45; i++) {

        bool was_grounded = state.player.grounded;

        game_update(&state, &empty_level, true);

        if (was_grounded && !state.player.grounded) {
            jump_count++;
        }
    }

    assert(jump_count >= 2);

    printf("All 16 game tests passed!\n");

    return 0;
}