#include "benchmark.h"
#include "performance.h"
#include "dtekv-lib.h"
#include "game.h"
#include "game_controller.h"
#include "graphics.h"
#include "level.h"
#include "config.h"

#define BENCHMARK_SAMPLES 100
#define BENCHMARK_WARMUP 10

#define BENCHMARK_LEVEL 0

static bool benchmark_reset(GameState *state)
{
    const Level *level = level_get(BENCHMARK_LEVEL);

    if (!level_load(state, level)) {
        return false;
    }

    state->selected_level_index = BENCHMARK_LEVEL;
    state->active_level_index = BENCHMARK_LEVEL;
    state->status = GAME_RUNNING;

    state->attempt_count = 1;
    state->attempt_ticks = 0;

    return true;
}

static bool benchmark_jump(int frame)
{
    return (frame % 40) == 20;
}

static void benchmark_logic(void)
{
    GameState state;
    PerformanceTotals totals = {0};

    PerformanceCounters before;
    PerformanceCounters after;
    PerformanceCounters sample;

    if (!benchmark_reset(&state)) {
        print("Benchmark initialization failed\n");
        return;
    }

    for (int i = 0;
         i < BENCHMARK_WARMUP + BENCHMARK_SAMPLES;
         i++) {

        // Ensure every update starts in a running state.
        if (state.status != GAME_RUNNING) {
            if (!benchmark_reset(&state)) {
                print("Benchmark reset failed\n");
                return;
            }
        }

        bool jump = benchmark_jump(i);

        // Warmup updates are not measured.
        if (i < BENCHMARK_WARMUP) {
            game_update(&state, jump);
            continue;
        }

        // Measure gameplay logic only.
        performance_read(&before);

        game_update(&state, jump);

        performance_read(&after);

        performance_diff(&before, &after, &sample);
        performance_accumulate(&totals, &sample);
    }

    print("\nExperiment A: Game logic and physics\n");
    performance_print_totals(&totals);
}

static void benchmark_overhead(void)
{
    PerformanceTotals totals = {0};

    PerformanceCounters before;
    PerformanceCounters after;
    PerformanceCounters sample;

    for (int i = 0;
         i < BENCHMARK_WARMUP + BENCHMARK_SAMPLES;
         i++) {

        performance_read(&before);
        performance_read(&after);

        if (i < BENCHMARK_WARMUP) {
            continue;
        }

        performance_diff(&before, &after, &sample);
        performance_accumulate(&totals, &sample);
    }

    print("\nMeasurement overhead benchmark\n");
    performance_print_totals(&totals);
}

static void benchmark_graphics(void)
{
    GameState state;
    PerformanceTotals totals = {0};

    PerformanceCounters before;
    PerformanceCounters after;
    PerformanceCounters sample;

    if (!benchmark_reset(&state)) {
        print("Benchmark initialization failed\n");
        return;
    }

    graphics_init();

    for (int i = 0;
         i < BENCHMARK_WARMUP + BENCHMARK_SAMPLES;
         i++) {

        if (state.status != GAME_RUNNING) {
            if (!benchmark_reset(&state)) {
                print("Benchmark reset failed\n");
                return;
            }
        }

        bool jump = benchmark_jump(i);

        // Update gameplay outside the measured interval.
        game_update(&state, jump);

        // Warmup frames.
        if (i < BENCHMARK_WARMUP) {
            graphics_draw_frame(&state);
            graphics_swap_buffers();
            continue;
        }

        // Measure graphics rendering only.
        performance_read(&before);

        graphics_draw_frame(&state);

        performance_read(&after);

        // Present the frame outside the measured interval.
        graphics_swap_buffers();

        performance_diff(&before, &after, &sample);
        performance_accumulate(&totals, &sample);
    }

    print("\nExperiment B: Graphics rendering\n");
    performance_print_totals(&totals);
}
static void benchmark_frame(void)
{
    GameState state;
    PerformanceTotals totals = {0};

    PerformanceCounters before;
    PerformanceCounters after;
    PerformanceCounters sample;

    if (!benchmark_reset(&state)) {
        print("Benchmark initialization failed\n");
        return;
    }

    graphics_init();

    for (int i = 0;
         i < BENCHMARK_WARMUP + BENCHMARK_SAMPLES;
         i++) {

        if (state.status != GAME_RUNNING) {
            if (!benchmark_reset(&state)) {
                print("Benchmark reset failed\n");
                return;
            }
        }

        bool jump = benchmark_jump(i);

        // Warmup frames.
        if (i < BENCHMARK_WARMUP) {
            game_update(&state, jump);
            graphics_draw_frame(&state);
            graphics_swap_buffers();
            continue;
        }

        // Measure complete frame processing.
        performance_read(&before);

        game_update(&state, jump);
        graphics_draw_frame(&state);
        graphics_swap_buffers();

        performance_read(&after);

        performance_diff(&before, &after, &sample);
        performance_accumulate(&totals, &sample);
    }

    print("\nExperiment C: Complete frame\n");
    performance_print_totals(&totals);
}

void benchmark_run(void)
{
    print("\nStarting performance benchmark\n");

    benchmark_overhead();
    benchmark_logic();
    benchmark_graphics();
    benchmark_frame();

    print("\nBenchmark complete\n");
}