#include "input.h"

// Hardware addresses
#define BUTTON_BASE 0x040000D0
#define SWITCH_BASE 0x04000010

// Hardware masks
#define BUTTON_MASK 0x01u
#define SWITCH_MASK 0x3FFu

#ifdef INPUT_TEST

static bool test_button = false;
static uint32_t test_switches = 0;

void input_set_button(bool pressed) {
    test_button = pressed;
}

void input_set_switches(uint32_t switches) {
    test_switches = switches & SWITCH_MASK;
}

#else

static volatile uint32_t *const button =
    (volatile uint32_t *) BUTTON_BASE;

static volatile uint32_t *const switches =
    (volatile uint32_t *) SWITCH_BASE;

#endif

// Button states
static bool current_button = false;
static bool previous_button = false;

// Switch states
static uint32_t current_switches = 0;
static uint32_t previous_switches = 0;

// Read gameplay button
static bool read_button(void) {
#ifdef INPUT_TEST
    return test_button;
#else
    return (*button & BUTTON_MASK) != 0;
#endif
}

// Read switches
static uint32_t read_switches(void) {
#ifdef INPUT_TEST
    return test_switches;
#else
    return *switches & SWITCH_MASK;
#endif
}

// Initialize input states
void input_init(void) {
    current_button = read_button();
    previous_button = current_button;

    current_switches = read_switches();
    previous_switches = current_switches;
}

// Update input states
void input_update(void) {
    previous_button = current_button;
    current_button = read_button();

    previous_switches = current_switches;
    current_switches = read_switches();
}

// Check whether the gameplay button is held
bool input_jump_held(void) {
    return current_button;
}

// Check whether the gameplay button was pressed
bool input_jump_pressed(void) {
    return current_button && !previous_button;
}

// Check whether the gameplay button was released
bool input_jump_released(void) {
    return !current_button && previous_button;
}

// Check whether a switch is on
bool input_switch_on(uint32_t mask) {
    return (current_switches & mask) != 0;
}

// Check whether a switch changed in either direction
bool input_switch_changed(uint32_t mask) {
    return ((current_switches ^ previous_switches) & mask) != 0; 
}

int input_get_level_index(void) {
    int index = 0;

    if (input_switch_on(SWITCH_LEVEL_BIT0)) {
        index += 1;
    }

    if (input_switch_on(SWITCH_LEVEL_BIT1)) {
        index +=2;
    }

    if (input_switch_on(SWITCH_LEVEL_BIT2)) {
        index += 4;
    }

    return index;
}