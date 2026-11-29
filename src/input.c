#include "input.h"
#include <stdint.h>

bool input_jump(void) {
    volatile uint32_t *buttons =
        (volatile uint32_t *) BUTTON_ADDRESS;

    return (*buttons & JUMP_BUTTON_MASK) != 0;
}