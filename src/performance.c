#include "performance.h"
#include "dtekv-lib.h"

void performance_read(PerformanceCounters *counters) {

    asm volatile("csrr %0, mcycle"
        : "=r"(counters->cycles)::"memory");

    asm volatile("csrr %0, minstret"
        : "=r"(counters->instructions)::"memory");
    
    asm volatile("csrr %0, mhpmcounter3"
        : "=r"(counters->memory_instructions)::"memory");

    asm volatile("csrr %0, mhpmcounter4"
        : "=r"(counters->icache_misses)::"memory");
    
    asm volatile("csrr %0, mhpmcounter5"
        : "=r"(counters->dcache_misses)::"memory");

    asm volatile("csrr %0, mhpmcounter6"
        : "=r"(counters->icache_stalls)::"memory");

    asm volatile("csrr %0, mhpmcounter7"
        : "=r"(counters->dcache_stalls)::"memory");

    asm volatile("csrr %0, mhpmcounter8"
        : "=r"(counters->hazard_stalls)::"memory");

    asm volatile("csrr %0, mhpmcounter9"
        : "=r"(counters->alu_stalls)::"memory");
}

void performance_diff(const PerformanceCounters *before, const PerformanceCounters *after, PerformanceCounters *result) {

    result->cycles = after->cycles - before->cycles;
    result->instructions = after->instructions - before->instructions;

    result->memory_instructions = after->memory_instructions - before->memory_instructions;

    result->icache_misses = after->icache_misses - before->icache_misses;
    result->dcache_misses = after->dcache_misses - before->dcache_misses;

    result->icache_stalls = after->icache_stalls - before->icache_stalls;
    result->dcache_stalls = after->dcache_stalls - before->dcache_stalls;

    result->hazard_stalls = after->hazard_stalls - before->hazard_stalls;
    result->alu_stalls = after->alu_stalls - before->alu_stalls;
}

void performance_print(const PerformanceCounters *counters) {

    print("\n--- Performance measurments ---\n");

    print("Clock cycles: ");
    print_dec(counters->cycles);

    print("\nRetired instructions: ");
    print_dec(counters->instructions);

    print("\nMemory instructions: ");
    print_dec(counters->memory_instructions);

    print("\nI-cache misses: ");
    print_dec(counters->icache_misses);

    print("\nD-cache misses: ");
    print_dec(counters->dcache_misses);

    print("\nI-cache stalls: ");
    print_dec(counters->icache_stalls);

    print("\nD-cache stalls: ");
    print_dec(counters->dcache_stalls);

    print("\nData hazard stalls: ");
    print_dec(counters->hazard_stalls);

    print("\nALU stalls: ");
    print_dec(counters->alu_stalls);

    print("\n--------------------------------\n");
}