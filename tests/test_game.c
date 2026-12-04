#include <assert.h>
#include <stdio.h>
#include "game_controller.h"
#include "input.h"

static void reset_state(GameState *state) {

    input_set_button(false);
    input_set_switches(0);
    input_init();

    assert(game_init(state));

    state->status = GAME_RUNNING;

    // Remove obstacles to isolate gameplay mechanics
    state->spike_count = 0;
    state->block_count = 0;
}

static void flick_switch(
    GameState *state,
    uint32_t switches
) {
    input_set_switches(switches);
    input_update();

    game_update_controls(state);
}

int main(void) {

    GameState state = {0};

    const Level *level = level_get(0);

    assert(level != 0);

    // Test 1: Automatic movement
    reset_state(&state);

    game_update(&state, false);

    assert(state.player.x == PLAYER_START_X + SCROLL_SPEED);

    // Test 2: Camera follows player
    assert(state.camera_x == SCROLL_SPEED);
    assert(state.player.x - state.camera_x == PLAYER_SCREEN_X);

    // Test 3: Grounded after normal movement
    assert(state.player.y == PLAYER_START_Y);
    assert(state.player.grounded);

    // Test 4: Jump
    game_update(&state, true);

    assert(state.player.y < PLAYER_START_Y);
    assert(!state.player.grounded);

    // Test 5: Pause
    flick_switch(&state, SWITCH_PAUSE);

    assert(state.status == GAME_PAUSED);

    int paused_x = state.player.x;
    int paused_y = state.player.y;

    game_update(&state, false);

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
    flick_switch(
        &state,
        SWITCH_RESTART | SWITCH_MENU
    );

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

    game_update(&state, false);

    assert(state.status == GAME_OVER);

    // Test 11: No movement after death
    int dead_x = state.player.x;

    game_update(&state, true);

    assert(state.player.x == dead_x);

    // Test 12: Restart after death
    flick_switch(&state, SWITCH_RESTART);

    assert(state.status == GAME_RUNNING);
    assert(state.spike_count == level->spike_count);
    assert(state.block_count == level->block_count);
    assert(state.player.x == level->start_x);
    assert(state.player.y == level->start_y);

    // Test 13: Level completion
    reset_state(&state);

    state.player.x = level->finish_x - 1;

    game_update(&state, false);

    assert(state.status == GAME_WON);
    assert(level_get_progress(&state, level) == 100);

    // Test 14: No movement after victory
    int won_x = state.player.x;

    game_update(&state, false);

    assert(state.player.x == won_x);

    // Test 15: Death takes priority over victory
    reset_state(&state);

    state.player.x = level->finish_x - 1;

    state.spike_count = 1;

    state.spikes[0] = (Spike){
        .x = level->finish_x,
        .y = GROUND_Y - 25,
        .width = 25,
        .height = 25
    };

    game_update(&state, false);

    assert(state.status == GAME_OVER);

    // Test 16: Holding jump causes repeated jumps
    reset_state(&state);

    int jump_count = 0;

    for (int i = 0; i < 45; i++) {

        bool was_grounded = state.player.grounded;

        game_update(&state, true);

        if (was_grounded && !state.player.grounded) {
            jump_count++;
        }
    }

    assert(jump_count >= 2);

    // Test 17: Initial level selection
    reset_state(&state);

    assert(state.selected_level_index == 0);
    assert(state.active_level_index == 0);

    // Test 18: Selection changes in menu
    state.status = GAME_MENU;

    flick_switch(&state, SWITCH_LEVEL_BIT0);

    assert(state.selected_level_index == 1);
    assert(state.active_level_index == 0);

    // Test 19: Unavailable level cannot start
    // Index 6 is reserved as an invalid selection
    flick_switch(
        &state,
        SWITCH_LEVEL_BIT2 |
        SWITCH_LEVEL_BIT1
    );

    assert(state.selected_level_index == 6);

    flick_switch(
        &state,
        SWITCH_LEVEL_BIT2 |
        SWITCH_LEVEL_BIT1 |
        SWITCH_START
    );

    assert(state.status == GAME_MENU);
    assert(state.active_level_index == 0);

    // Test 20: Valid level can start
    flick_switch(&state, 0);

    assert(state.selected_level_index == 0);
    assert(state.active_level_index == 0);
    assert(state.status == GAME_RUNNING);

    // Test 21: Selection locked during gameplay
    flick_switch(&state, SWITCH_LEVEL_BIT1);

    assert(state.status == GAME_RUNNING);
    assert(state.selected_level_index == 0);
    assert(state.active_level_index == 0);

    // Test 22: Restart preserves active level
    flick_switch(
        &state,
        SWITCH_LEVEL_BIT1 |
        SWITCH_RESTART
    );

    assert(state.status == GAME_RUNNING);
    assert(state.active_level_index == 0);
    assert(state.player.x == level->start_x);
    assert(state.player.y == level->start_y);
    assert(state.spike_count == level->spike_count);
    assert(state.block_count == level->block_count);

    // Test 23: Returning to menu unlocks selection
    flick_switch(
        &state,
        SWITCH_LEVEL_BIT1 |
        SWITCH_RESTART |
        SWITCH_MENU
    );

    assert(state.status == GAME_MENU);
    assert(state.selected_level_index == 2);
    assert(state.active_level_index == 0);

    // Test 24: Invalid binary selection
    flick_switch(
        &state,
        SWITCH_LEVEL_BIT2 |
        SWITCH_LEVEL_BIT0 |
        SWITCH_LEVEL_BIT1 |
        SWITCH_RESTART |
        SWITCH_MENU
    );

    assert(state.selected_level_index == 7);
    assert(state.status == GAME_MENU);

    // Test 25: Cannot start invalid level
    flick_switch(
        &state,
        SWITCH_LEVEL_BIT2 |
        SWITCH_LEVEL_BIT0 |
        SWITCH_LEVEL_BIT1 |
        SWITCH_RESTART |
        SWITCH_MENU |
        SWITCH_START
    );

    assert(state.status == GAME_MENU);
    assert(state.active_level_index == 0);

    // Test 26: Initial selection reads switch positions
    input_set_switches(SWITCH_LEVEL_BIT1);
    input_init();

    assert(game_init(&state));

    assert(state.status == GAME_MENU);
    assert(state.selected_level_index == 2);
    assert(state.active_level_index == 0);

    // Test 27: Start level 2
input_set_switches(SWITCH_LEVEL_BIT0);
input_init();

assert(game_init(&state));

assert(state.selected_level_index == 1);

flick_switch(
    &state,
    SWITCH_LEVEL_BIT0 | SWITCH_START
);

const Level *second_level = level_get(1);

assert(state.status == GAME_RUNNING);
assert(state.active_level_index == 1);
assert(state.spike_count == second_level->spike_count);
assert(state.block_count == second_level->block_count);
assert(state.spikes[0].x == second_level->spikes[0].x);


// Test 28: Restart level 2 with different selection
flick_switch(
    &state,
    SWITCH_LEVEL_BIT1 |
    SWITCH_START |
    SWITCH_RESTART
);

assert(state.status == GAME_RUNNING);
assert(state.active_level_index == 1);
assert(state.spike_count == second_level->spike_count);
assert(state.block_count == second_level->block_count);
assert(state.player.x == second_level->start_x);


// Test 29: Return to menu and select level 3
flick_switch(
    &state,
    SWITCH_LEVEL_BIT1 |
    SWITCH_START |
    SWITCH_RESTART |
    SWITCH_MENU
);

assert(state.status == GAME_MENU);
assert(state.selected_level_index == 2);
assert(state.active_level_index == 1);


// Test 30: Start level 3
flick_switch(
    &state,
    SWITCH_LEVEL_BIT1 |
    SWITCH_RESTART |
    SWITCH_MENU
);

const Level *third_level = level_get(2);

assert(state.status == GAME_RUNNING);
assert(state.active_level_index == 2);
assert(state.spike_count == third_level->spike_count);
assert(state.block_count == third_level->block_count);
assert(state.spikes[0].x == third_level->spikes[0].x);


// Test 31: Level-specific finish position
state.spike_count = 0;
state.block_count = 0;

state.player.x = level_get(0)->finish_x - 1;

game_update(&state, false);

assert(state.status == GAME_RUNNING);

state.player.x = third_level->finish_x - 1;

game_update(&state, false);

assert(state.status == GAME_WON);
assert(level_get_progress(&state, third_level) == 100);

    // Test 32: Start, restart and finish each newly registered level.
    for (int i = 3; i < 6; i++) {
        uint32_t selection = 0;
        if (i & 1) selection |= SWITCH_LEVEL_BIT0;
        if (i & 2) selection |= SWITCH_LEVEL_BIT1;
        if (i & 4) selection |= SWITCH_LEVEL_BIT2;
        input_set_switches(selection);
        input_init();
        assert(game_init(&state));
        assert(state.selected_level_index == i);
        flick_switch(&state, selection | SWITCH_START);
        const Level *new_level = level_get(i);
        assert(new_level != NULL);
        assert(state.status == GAME_RUNNING);
        assert(state.active_level_index == i);
        assert(state.spike_count == new_level->spike_count);
        assert(state.block_count == new_level->block_count);
        assert(state.player.x == new_level->start_x);
        flick_switch(&state, SWITCH_START | SWITCH_RESTART);
        assert(state.status == GAME_RUNNING);
        assert(state.active_level_index == i);
        assert(state.player.x == new_level->start_x);
        state.spike_count = 0;
        state.block_count = 0;
        state.player.x = new_level->finish_x - 1;
        game_update(&state, false);
        assert(state.status == GAME_WON);
        assert(level_get_progress(&state, new_level) == 100);
    }

    printf("All 32 game tests passed!\n");

    return 0;
}