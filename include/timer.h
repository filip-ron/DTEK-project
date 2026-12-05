/*
 * timer.h
 * Authors: Filip Rönström and Edward Åsbrink
 *
 * Public interface for hardware timer initialization,
 * interrupt handling and game tick consumption.
 */

#ifndef TIMER_H
#define TIMER_H

#include <stdbool.h>

// DTEK-V hardware timer interrupt cause number.
#define TIMER_IRQ_CAUSE 16

void timer_init(void);
void timer_handle_interrupt(void);
bool timer_consume_tick(void);

#endif