#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <stdint.h>

// Switch assignments
#define SWITCH_PAUSE (1u << 9)
#define SWITCH_RESTART (1u << 8)
#define SWITCH_MENU (1u << 7)
#define SWITCH_START (1u << 6)
#define SWITCH_LEVEL_BIT0 (1u << 0)
#define SWITCH_LEVEL_BIT1 (1u << 1)
#define SWITCH_LEVEL_BIT2 (1u << 2)

// Initialize and update input states
void input_init(void);
void input_update(void);

// Gameplay button
bool input_jump_held(void);
bool input_jump_pressed(void);
bool input_jump_released(void);

// Switch states
bool input_switch_on(uint32_t mask);
bool input_switch_changed(uint32_t mask);
int input_get_level_index(void);

// Local testing
#ifdef INPUT_TEST
void input_set_button(bool pressed);
void input_set_switches(uint32_t switches);
#endif

#endif