#include <assert.h>
#include <stdio.h>
#include "level.h"

static void test_physics_reset(void) {

    GameState state = {0};

    const Level *level = level_get(0);

    assert(level_load(&state, level));

    state.player.velocity_y = -8;
    state.player.grounded = false;

    level_reset_player(&state, level);

    assert(state.player.velocity_y == 0);
    assert(state.player.grounded);
    assert(state.player.x == level->start_x);
    assert(state.player.y == level->start_y);
}

int main(void) {

    GameState state = {0};


    // Test 1: Retrieve existing level
    const Level *level = level_get(0);

    assert(level != 0);

    printf("Test 1 passed: Retrieve level\n");


    // Test 2: Invalid level index
    assert(level_get(-1) == 0);
    assert(level_get(level_get_count()) == 0);
    assert(level_get(7) == 0);

    printf("Test 2 passed: Invalid level index\n");


    // Test 3: Load level
    assert(level_load(&state, level));

    assert(state.spike_count == 5);
    assert(state.block_count == 3);

    printf("Test 3 passed: Load level\n");


    // Test 4: Spike coordinates
    assert(state.spikes[0].x == 180);
    assert(state.spikes[0].y == 175);
    assert(state.spikes[0].height == 25);
    assert(state.spikes[0].width == 25);
    assert(state.spikes[4].x == 750);

    printf("Test 4 passed: Spike coordinates\n");


    // Test 5: Block coordinates
    assert(state.blocks[0].x == 420);
    assert(state.blocks[0].y == 170);
    assert(state.blocks[1].height == 50);
    assert(state.blocks[1].width == 50);
    assert(state.blocks[2].x == 850);

    printf("Test 5 passed: Block coordinates\n");


    // Test 6: Player initialization
    assert(state.player.x == level->start_x);
    assert(state.player.y == level->start_y);
    assert(state.player.height == PLAYER_HEIGHT);
    assert(state.player.width == PLAYER_WIDTH);
    assert(state.camera_x == 0);

    printf("Test 6 passed: Player initialization\n");


    // Test 7: Reset player
    state.player.x = 500;
    state.player.y = 100;
    state.camera_x = 450;

    level_reset_player(&state, level);

    assert(state.player.x == level->start_x);
    assert(state.player.y == level->start_y);
    assert(state.camera_x == 0);

    printf("Test 7 passed: Reset player\n");


    // Test 8: Reload restores original obstacles
    state.spikes[0].x = 999;
    state.blocks[0].x = 999;

    assert(level_load(&state, level));

    assert(state.spikes[0].x == 180);
    assert(state.blocks[0].x == 420);

    printf("Test 8 passed: Reload level\n");


    // Test 9: Too many spikes
    Level invalid_level = *level;

    invalid_level.spike_count = MAX_SPIKES + 1;

    assert(!level_load(&state, &invalid_level));
    assert(state.spike_count == 5);

    printf("Test 9 passed: Too many spikes\n");


    // Test 10: Too many blocks
    invalid_level = *level;

    invalid_level.block_count = MAX_BLOCKS + 1;

    assert(!level_load(&state, &invalid_level));
    assert(state.block_count == 3);

    printf("Test 10 passed: Too many blocks\n");


    // Test 11: Null arguments
    assert(!level_load(0, level));
    assert(!level_load(&state, 0));

    printf("Test 11 passed: Null arguments\n");


    // Test 12: Invalid finish position
    invalid_level = *level;

    invalid_level.finish_x = invalid_level.start_x;

    assert(!level_load(&state, &invalid_level));

    printf("Test 12 passed: Invalid finish position\n");


    // Test 13: Zero percent progress
    state.player.x = level->start_x;

    assert(level_get_progress(&state, level) == 0);

    printf("Test 13 passed: Zero percent progress\n");


    // Test 14: Halfway progress
    state.player.x =
        level->start_x +
        (level->finish_x - level->start_x) / 2;

    assert(level_get_progress(&state, level) == 50);

    printf("Test 14 passed: Halfway progress\n");


    // Test 15: Completed level
    state.player.x = level->finish_x;

    assert(level_get_progress(&state, level) == 100);

    printf("Test 15 passed: Completed level\n");


    // Test 16: Progress clamping
    state.player.x = level->start_x - 100;

    assert(level_get_progress(&state, level) == 0);

    state.player.x = level->finish_x + 100;

    assert(level_get_progress(&state, level) == 100);

    printf("Test 16 passed: Progress clamping\n");


    // Test 17: Invalid obstacle arrays
    invalid_level = *level;
    invalid_level.spikes = 0;

    assert(!level_load(&state, &invalid_level));

    invalid_level = *level;
    invalid_level.blocks = 0;

    assert(!level_load(&state, &invalid_level));

    printf("Test 17 passed: Invalid obstacle arrays\n");


    // Test 18: Loading preserves game status
    state.status = GAME_PAUSED;

    assert(level_load(&state, level));
    assert(state.status == GAME_PAUSED);

    printf("Test 18 passed: Game status preservation\n");


    // Test 19: Non-square obstacle dimensions
    const Spike custom_spikes[] = {
        {
            .x = 200,
            .y = 170,
            .height = 30,
            .width = 15,
            .upside_down = true
        }
    };

    const Block custom_blocks[] = {
        {
            .x = 300,
            .y = 180,
            .height = 20,
            .width = 60
        }
    };

    Level custom_level = *level;

    custom_level.spikes = custom_spikes;
    custom_level.spike_count = 1;

    custom_level.blocks = custom_blocks;
    custom_level.block_count = 1;

    assert(level_load(&state, &custom_level));

    assert(state.spike_count == 1);
    assert(state.block_count == 1);

    assert(state.spikes[0].height == 30);
    assert(state.spikes[0].width == 15);
    assert(state.spikes[0].upside_down == true);

    assert(state.blocks[0].height == 20);
    assert(state.blocks[0].width == 60);

    printf("Test 19 passed: Non-square obstacle dimensions\n");


    // Test 20: Empty level
    custom_level.spikes = 0;
    custom_level.spike_count = 0;

    custom_level.blocks = 0;
    custom_level.block_count = 0;

    assert(level_load(&state, &custom_level));

    assert(state.spike_count == 0);
    assert(state.block_count == 0);

    printf("Test 20 passed: Empty level\n");

    test_physics_reset();

    // Test 22: Level registration
    assert(level_get_count() == 6);

    for (int i = 0; i < level_get_count(); i++) {

        const Level *registered_level = level_get(i);

        assert(registered_level != 0);
        assert(level_load(&state, registered_level));

        assert(state.spike_count ==
           registered_level->spike_count);

        assert(state.block_count ==
           registered_level->block_count);

        assert(state.player.x ==
           registered_level->start_x);

        assert(state.player.y ==
           registered_level->start_y);

        assert(level_get_progress(
         &state, registered_level
            ) == 0);
    }

printf("Test 22 passed: Level registration\n");


    // Test 23: Increasing level lengths
    for (int i = 1; i < level_get_count(); i++) {
        const Level *previous = level_get(i - 1);
        const Level *current = level_get(i);
        assert(current->finish_x - current->start_x >
               previous->finish_x - previous->start_x);
    }

    printf("Test 23 passed: Increasing level lengths\n");


        printf("\nAll 23 level tests passed!\n");

        return 0;
}