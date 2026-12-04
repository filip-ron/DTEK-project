#include <stdint.h>
#include "timer.h"
#include "config.h"

#define TIMER_BASE 0x04000020
#define TIMER_CLOCK_HZ 30000000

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

static volatile uint32_t *const timer = 
    (volatile uint32_t *) TIMER_BASE;

static volatile unsigned int pending_ticks = 0;

void timer_init(void) {
    unsigned int period =
        (TIMER_CLOCK_HZ / GAME_TICK_HZ) - 1;

    // Stop timer during config
    timer[TIMER_CONTROL] = TIMER_STOP;

    // Reset pending ticks and interrupt status
    pending_ticks = 0;
    timer[TIMER_STATUS] = 0;

    // Configure the timer period
    timer[TIMER_PERIODL] = period & 0xFFFF;
    timer[TIMER_PERIODH] = (period >> 16) & 0xFFFF;

    // Enable timer interrupt in mie
    asm volatile(
        "csrs mie, %0"
        :
        : "r"(TIMER_IRQ_MASK)
        : "memory"
    );

    
    
    // Start timer in continous interrupt mode
    timer[TIMER_CONTROL] =
        TIMER_ITO | TIMER_CONT | TIMER_START;
    
    // Enable global machine interrupts
    asm volatile(
        "csrs mstatus, %0"
        :
        : "r"(MSTATUS_MIE_MASK)
        : "memory"
    );
}

void timer_handle_interrupt(void) {
    // Acknowledge the timer interrupt
    timer[TIMER_STATUS] = 0;

    // Register a pending game update
    pending_ticks++;
}

bool timer_consume_tick(void) {
   
   // Avoid disabling interrupts when no tick is available
   if (pending_ticks == 0) {
    return false;
   }
    
   unsigned int previous_status;

    // Temporarly disable global interrupts and save mstatus
    asm volatile(
        "csrrc %0, mstatus, %1" 
        : "=r"(previous_status) 
        : "r"(MSTATUS_MIE_MASK)
        : "memory"
    );

    // Critical section
    bool available = pending_ticks > 0;

    if (available) { 
        pending_ticks--;
    }

    // Restore previous interrupt-enable state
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