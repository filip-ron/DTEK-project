#include <assert.h>
#include <stdio.h>
#include "input.h"

int main(void) {

    // Test 1: Initial input state
    input_set_button(false);
    input_set_switches(0);
    input_init();

    assert(!input_jump_held());
    assert(!input_jump_pressed());
    assert(!input_jump_released());
    assert(!input_switch_changed(SWITCH_PAUSE));

    printf("Test 1 passed: Initial state\n");


    // Test 2: Jump button pressed
    input_set_button(true);
    input_update();

    assert(input_jump_held());
    assert(input_jump_pressed());
    assert(!input_jump_released());

    printf("Test 2 passed: Button pressed\n");


    // Test 3: Jump button held
    input_update();

    assert(input_jump_held());
    assert(!input_jump_pressed());
    assert(!input_jump_released());

    printf("Test 3 passed: Button held\n");


    // Test 4: Jump button released
    input_set_button(false);
    input_update();

    assert(!input_jump_held());
    assert(!input_jump_pressed());
    assert(input_jump_released());

    printf("Test 4 passed: Button released\n");


    // Test 5: Switch rising edge
    input_set_switches(SWITCH_PAUSE);
    input_update();

    assert(input_switch_on(SWITCH_PAUSE));
    assert(input_switch_changed(SWITCH_PAUSE));

    printf("Test 5 passed: Switch 0 -> 1\n");


    // Test 6: Switch remains on
    input_update();

    assert(input_switch_on(SWITCH_PAUSE));
    assert(!input_switch_changed(SWITCH_PAUSE));

    printf("Test 6 passed: Unchanged switch\n");


    // Test 7: Switch falling edge
    input_set_switches(0);
    input_update();

    assert(!input_switch_on(SWITCH_PAUSE));
    assert(input_switch_changed(SWITCH_PAUSE));

    printf("Test 7 passed: Switch 1 -> 0\n");


    // Test 8: Switch remains off
    input_update();

    assert(!input_switch_on(SWITCH_PAUSE));
    assert(!input_switch_changed(SWITCH_PAUSE));

    printf("Test 8 passed: Switch remains off\n");


    // Test 9: Independent switch states
    input_set_switches(SWITCH_PAUSE | SWITCH_RESTART);
    input_update();

    assert(input_switch_changed(SWITCH_PAUSE));
    assert(input_switch_changed(SWITCH_RESTART));
    assert(!input_switch_changed(SWITCH_MENU));

    input_set_switches(SWITCH_RESTART);
    input_update();

    assert(input_switch_changed(SWITCH_PAUSE));
    assert(!input_switch_changed(SWITCH_RESTART));

    printf("Test 9 passed: Independent switches\n");


    // Test 10: Switch already on during initialization
    input_set_switches(SWITCH_PAUSE);
    input_init();

    assert(input_switch_on(SWITCH_PAUSE));
    assert(!input_switch_changed(SWITCH_PAUSE));

    printf("Test 10 passed: Switch initialization\n");


    // Test 11: Ignore bits outside the ten switches
    input_set_switches(0xFFFFFC00u);
    input_update();

    assert(!input_switch_on(0xFFFFFFFFu));

    printf("Test 11 passed: Switch masking\n");


    // Test 12: Button and switch simultaneously
    input_set_button(true);
    input_set_switches(SWITCH_PAUSE);
    input_update();

    assert(input_jump_pressed());
    assert(input_switch_changed(SWITCH_PAUSE));

    printf("Test 12 passed: Simultaneous input\n");


    // Test 13: Start switch in both directions
    input_set_switches(0);
    input_init();

    input_set_switches(SWITCH_START);
    input_update();

    assert(input_switch_on(SWITCH_START));
    assert(input_switch_changed(SWITCH_START));

    input_update();

    assert(!input_switch_changed(SWITCH_START));

    input_set_switches(0);
    input_update();

    assert(!input_switch_on(SWITCH_START));
    assert(input_switch_changed(SWITCH_START));

    printf("Test 13 passed: Start switch\n");


    // Test 14: Menu switch in both directions
    input_set_switches(SWITCH_MENU);
    input_update();

    assert(input_switch_changed(SWITCH_MENU));
    assert(!input_switch_changed(SWITCH_START));

    input_set_switches(0);
    input_update();

    assert(input_switch_changed(SWITCH_MENU));

    printf("Test 14 passed: Menu switch\n");


    // Test 15: Button held during initialization
    input_set_button(true);
    input_init();

    assert(input_jump_held());
    assert(!input_jump_pressed());
    assert(!input_jump_released());

    printf("Test 15 passed: Button initialization\n");


// Test 16: Binary level selection
input_set_switches(0);
input_init();

assert(input_get_level_index() == 0);

input_set_switches(SWITCH_LEVEL_BIT0);
input_update();

assert(input_get_level_index() == 1);

input_set_switches(SWITCH_LEVEL_BIT1);
input_update();

assert(input_get_level_index() == 2);

input_set_switches(
    SWITCH_LEVEL_BIT0 | SWITCH_LEVEL_BIT1
);
input_update();

assert(input_get_level_index() == 3);

printf("Test 16 passed: Binary level selection\n");


// Test 17: Independent level selection
input_set_switches(
    SWITCH_LEVEL_BIT0 |
    SWITCH_START |
    SWITCH_PAUSE |
    SWITCH_RESTART |
    SWITCH_MENU
);

input_update();

assert(input_get_level_index() == 1);

printf("Test 17 passed: Independent level selection\n");

printf("\nAll 17 test passed!\n");

    

    return 0;
}