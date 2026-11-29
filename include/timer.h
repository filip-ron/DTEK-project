#ifndef TIMER_H
#define TIMER_H

#include <stdbool.h>
#define TIMER_IRQ_CAUSE 16

void timer_init(void);
void timer_handle_interrupt(void);
bool timer_consume_tick(void);

#endif