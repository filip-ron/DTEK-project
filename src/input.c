/*
 * input.c
 * Authors: Filip Rönström and [Partner's name]
 *
 * Handles memory-mapped button and switch input,
 * including held states and input change detection.
 */

#include "input.h"

// Hardware addresses
#define BUTTON_BASE 0x040000D0
#define SWITCH_BASE 0x04000010

// Select the gameplay button and the ten hardware switch bits.
#define BUTTON_MASK 0x01u
#define SWITCH_MASK 0x3FFu


static volatile uint32_t *const button = (volatile uint32_t *) BUTTON_BASE;

static volatile uint32_t *const switches = (volatile uint32_t *) SWITCH_BASE;



// Store current and previous input samples to detect
// changes between consecutive game ticks.

// Button states
static bool current_button = false;
static bool previous_button = false;

// Switch states
static uint32_t current_switches = 0;
static uint32_t previous_switches = 0;

// Read gameplay button
static bool read_button(void) {
    
    return (*button & BUTTON_MASK) != 0;
}

// Read switches
static uint32_t read_switches(void) {

    return *switches & SWITCH_MASK;
}

// Initialize both input samples to the current hardware state
// to prevent false change detection at startup.
void input_init(void) {
    current_button = read_button();
    previous_button = current_button;

    current_switches = read_switches();
    previous_switches = current_switches;
}

// Preserve the previous input sample before reading new hardware states.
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

// XOR identifies bits that changed between input samples.
// The mask selects which switch changes to check.
bool input_switch_changed(uint32_t mask) {
    return ((current_switches ^ previous_switches) & mask) != 0; 
}

/*
 * Interprets switches SW0-SW2 as a three-bit binary number.
 * Returns a zero-based level index between 0 and 7.
 * Level availability is validated by the game controller.
 */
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