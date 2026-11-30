#include <assert.h>
#include <stdio.h>
#include "collision.h"
#include "player.h"

static void reset_state(GameState *state) {

    state->status = GAME_RUNNING;
    state->spike_count = 0;
    state->block_count = 0;
    state->camera_x = 0;

    player_init(&state->player, 50, PLAYER_START_Y);
}

int main(void) {

    GameState state = {0};

    // Test 1: Ground collision
    reset_state(&state);

    state.player.y = GROUND_Y;
    state.player.velocity_y = 5;

    collision_update(&state, PLAYER_START_Y);

    assert(state.player.y == PLAYER_START_Y);
    assert(state.player.grounded);
    assert(state.player.velocity_y == 0);

    // Test 2: Airborne player
    reset_state(&state);

    state.player.y = 100;

    collision_update(&state, 100);

    assert(!state.player.grounded);

    // Test 3: Landing on a block
    reset_state(&state);

    state.block_count = 1;

    state.blocks[0] = (Block){
        .x = 100, .y = 150,
        .width = 40, .height = 50
    };

    state.player.x = 110;
    state.player.y = 135;
    state.player.velocity_y = 10;

    collision_update(&state, 125);

    assert(state.player.y == 130);
    assert(state.player.grounded);
    assert(state.player.velocity_y == 0);
    assert(state.status == GAME_RUNNING);

    // Test 4: Exact contact with block top
    state.player.y = 130;

    collision_update(&state, 130);

    assert(state.player.grounded);
    assert(state.status == GAME_RUNNING);

    // Test 5: Side collision
    state.player.x = 90;
    state.player.y = 160;
    state.player.velocity_y = 0;

    collision_update(&state, 160);

    assert(state.status == GAME_OVER);

    // Test 6: Walking off a block
    state.status = GAME_RUNNING;
    state.player.x = 140;
    state.player.y = 130;
    state.player.grounded = true;

    collision_update(&state, 130);

    assert(!state.player.grounded);
    assert(state.status == GAME_RUNNING);

    // Test 7: Collision with spike
    reset_state(&state);

    state.spike_count = 1;

    state.spikes[0] = (Spike){
        .x = 100, .y = 175,
        .width = 25, .height = 25,
        .upside_down = false
    };

    state.player.x = 105;
    state.player.y = 180;

    collision_update(&state, 180);

    assert(state.status == GAME_OVER);

    // Test 8: Bounding box overlap without triangle overlap
    state.status = GAME_RUNNING;
    state.player.x = 81;
    state.player.y = 156;

    collision_update(&state, 156);

    assert(state.status == GAME_RUNNING);

    // Test 9: Camera-independent collision
    state.camera_x = 500;
    state.player.x = 105;
    state.player.y = 180;

    collision_update(&state, 180);

    assert(state.status == GAME_OVER);

    // Test 10: Upside-down spike
    reset_state(&state);

    state.spike_count = 1;

    state.spikes[0] = (Spike){
        .x = 100, .y = 50,
        .width = 25, .height = 25,
        .upside_down = true
    };

    state.player.x = 105;
    state.player.y = 50;

    collision_update(&state, 50);

    assert(state.status == GAME_OVER);

    // Test 11: Single-row spike
    reset_state(&state);

    state.spike_count = 1;

    state.spikes[0] = (Spike){
        .x = 50, .y = 190,
        .width = 25, .height = 1
    };

    collision_update(&state, PLAYER_START_Y);

    assert(state.status == GAME_OVER);

    // Test 12: Collision with underside of block
    reset_state(&state);

    state.block_count = 1;

    state.blocks[0] = (Block){
        .x = 50, .y = 100,
        .width = 40, .height = 30
    };

    state.player.y = 125;
    state.player.velocity_y = -10;

    collision_update(&state, 135);

    assert(state.status == GAME_OVER);

    printf("All 12 collision tests passed!\n");

    return 0;
}