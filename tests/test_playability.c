#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game_controller.h"

#define MIN_Y (-256)
#define MAX_Y VGA_HEIGHT
#define Y_COUNT (MAX_Y - MIN_Y + 1)

#define MIN_V JUMP_VELOCITY
#define MAX_V MAX_FALL_SPEED
#define V_COUNT (MAX_V - MIN_V + 1)

#define MAX_STATES (Y_COUNT * V_COUNT * 2)

typedef struct {
    int y;
    int velocity_y;
    bool grounded;
} PhysicsState;

static PhysicsState current[MAX_STATES];
static PhysicsState next[MAX_STATES];

static bool seen[Y_COUNT][V_COUNT][2];

static int test_level_playability(int index) {

    GameState state = {0};

    const Level *level = level_get(index);

    assert(level != 0);
    assert(level_load(&state, level));

    state.active_level_index = index;

    current[0] = (PhysicsState){
        .y = state.player.y,
        .velocity_y = state.player.velocity_y,
        .grounded = state.player.grounded
    };

    int current_count = 1;
    int world_x = state.player.x;

    int max_ticks =
        (level->finish_x - level->start_x)
        / SCROLL_SPEED + 2;

    for (int tick = 0; tick < max_ticks; tick++) {

        int next_count = 0;

        memset(seen, 0, sizeof(seen));

        for (int i = 0; i < current_count; i++) {

            for (int jump = 0; jump <= 1; jump++) {

                state.status = GAME_RUNNING;

                state.player.x = world_x;
                state.player.y = current[i].y;
                state.player.velocity_y =
                    current[i].velocity_y;
                state.player.grounded =
                    current[i].grounded;

                game_update(&state, jump != 0);

                if (state.status == GAME_WON) {

                    printf(
                        "Level %d is beatable in %d ticks!\n",
                        index + 1,
                        tick + 1
                    );

                    return 0;
                }

                if (state.status == GAME_OVER) {
                    continue;
                }

                int y = state.player.y - MIN_Y;

                int v =
                    state.player.velocity_y - MIN_V;

                int g = state.player.grounded ? 1 : 0;

                assert(y >= 0 && y < Y_COUNT);
                assert(v >= 0 && v < V_COUNT);

                if (seen[y][v][g]) {
                    continue;
                }

                seen[y][v][g] = true;

                next[next_count++] = (PhysicsState){
                    .y = state.player.y,
                    .velocity_y = state.player.velocity_y,
                    .grounded = state.player.grounded
                };
            }
        }

        if (next_count == 0) {

            printf(
                "Level %d: No surviving paths at world x = %d\n",
                index + 1,
                world_x + SCROLL_SPEED
            );

            return 1;
        }

        memcpy(
            current,
            next,
            next_count * sizeof(PhysicsState)
        );

        current_count = next_count;
        world_x += SCROLL_SPEED;
    }

    printf(
        "Level %d: No winning path found.\n",
        index + 1
    );

    return 1;
}

int main(void) {

    int count = level_get_count();

    assert(count == 6);

    for (int i = 0; i < count; i++) {

        if (test_level_playability(i) != 0) {

            printf("Level %d failed!\n", i + 1);

            return 1;
        }
    }

    printf("All %d levels are beatable!\n", count);

    return 0;
}