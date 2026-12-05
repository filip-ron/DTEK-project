/*
 * timer.c
 * Authors: Filip Rönström and Edward Åsbrink
 *
 * Implements interrupt-driven game timing using the
 * DTEK-V hardware timer and RISC-V control and status registers.
 */

#include <stdint.h>
#include "timer.h"
#include "config.h"

// Memory-mapped hardware timer address and input clock frequency.
#define TIMER_BASE 0x04000020
#define TIMER_CLOCK_HZ 30000000

// Timer register indices relative to the base address.
#define TIMER_STATUS 0
#define TIMER_CONTROL 1
#define TIMER_PERIODL 2
#define TIMER_PERIODH 3

// Timer control bitmasks
#define TIMER_ITO (1u << 0)
#define TIMER_CONT (1u << 1)
#define TIMER_START (1u << 2)
#define TIMER_STOP (1u << 3)

// Interrupt bitmasks
#define TIMER_IRQ_MASK (1u << TIMER_IRQ_CAUSE)
#define MSTATUS_MIE_MASK (1u << 3)

// Volatile ensures that hardware register accesses are not
// optimized away by the compiler.
static volatile uint32_t *const timer = (volatile uint32_t *) TIMER_BASE;

// Counts timer interrupts that have not yet been consumed
// by the main loop. Shared between the interrupt handler
// and the main program.
static volatile unsigned int pending_ticks = 0;

/*
 * Configures the hardware timer to generate periodic interrupts
 * at GAME_TICK_HZ and enables machine-level interrupts.
 */
void timer_init(void) {
    unsigned int period = (TIMER_CLOCK_HZ / GAME_TICK_HZ) - 1;

    // Stop timer during config
    timer[TIMER_CONTROL] = TIMER_STOP;

    // Reset pending ticks and interrupt status
    pending_ticks = 0;
    timer[TIMER_STATUS] = 0;

    // Split the 32-bit timer period into two 16-bit registers.
    timer[TIMER_PERIODL] = period & 0xFFFF;
    timer[TIMER_PERIODH] = (period >> 16) & 0xFFFF;

    // Enable the individual timer interrupt by setting its bit in mie.
    asm volatile(
        "csrs mie, %0"
        :
        : "r"(TIMER_IRQ_MASK)
        : "memory"
    );

    // Start timer in continous interrupt mode
    timer[TIMER_CONTROL] = TIMER_ITO | TIMER_CONT | TIMER_START;
    
    // Enable global machine-mode interrupts by setting MIE in mstatus.
    asm volatile(
        "csrs mstatus, %0"
        :
        : "r"(MSTATUS_MIE_MASK)
        : "memory"
    );
}

/*
 * Acknowledges the hardware interrupt and records a pending tick.
 * Gameplay and rendering are handled outside the interrupt handler
 * to keep interrupt processing short.
 */
void timer_handle_interrupt(void) {
    // Acknowledge the timer interrupt
    timer[TIMER_STATUS] = 0;

    // Register a pending game update
    pending_ticks++;
}

/*
 * Consumes one pending game tick, if available.
 * Temporarily disables interrupts while accessing the shared
 * tick counter to prevent race conditions with the interrupt handler.
 */
bool timer_consume_tick(void) {
   
   // Avoid disabling interrupts when no tick is available
   if (pending_ticks == 0) {
    return false;
   }
    
   unsigned int previous_status;

    // Atomically clear the global interrupt-enable bit and
    // save the previous mstatus value.
    asm volatile(
        "csrrc %0, mstatus, %1" 
        : "=r"(previous_status) 
        : "r"(MSTATUS_MIE_MASK)
        : "memory"
    );

    // Critical section: check and decrement the shared counter
    // without interference from the timer interrupt handler.
    bool available = pending_ticks > 0;

    if (available) { 
        pending_ticks--;
    }

    // Re-enable interrupts only if they were enabled before
    // entering the critical section.
    if (previous_status & MSTATUS_MIE_MASK) {
        asm volatile(
            "csrs mstatus, %0"
            :
            : "r"(MSTATUS_MIE_MASK)
            : "memory"
        );
    }
    return available;
}