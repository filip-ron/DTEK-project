#ifndef PERFORMANCE_H
#define PERFORMANCE_H

#include <stdint.h>

typedef struct {
    uint32_t cycles;
    uint32_t instructions;
    uint32_t memory_instructions;
    uint32_t icache_misses;
    uint32_t dcache_misses;
    uint32_t icache_stalls;
    uint32_t dcache_stalls;
    uint32_t hazard_stalls;
    uint32_t alu_stalls;
} PerformanceCounters;

typedef struct {
    uint64_t cycles;
    uint64_t instructions;
    uint64_t memory_instructions;
    uint64_t icache_misses;
    uint64_t dcache_misses;
    uint64_t icache_stalls;
    uint64_t dcache_stalls;
    uint64_t hazard_stalls;
    uint64_t alu_stalls;
    uint32_t samples;
} PerformanceTotals;

void performance_read(PerformanceCounters *counters);

void performance_diff(const PerformanceCounters *before, const PerformanceCounters *after, PerformanceCounters *result);

void performance_print(const PerformanceCounters *counters);

void performance_accumulate(PerformanceTotals *totals, const PerformanceCounters *sample);

void performance_print_totals(const PerformanceTotals *totals);

#endif