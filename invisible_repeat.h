#include "timer.h"
uint16_t last_pressed_keycode = KC_NO;
uint16_t first_activator = KC_NO;
uint16_t second_activator = KC_NO;
int timer = 0;

bool tap_code_invisible_repeat(uint16_t keycode, const keyrecord_t *record) {
    if (keycode == KC_NO) {
        return false;
    }
    tap_code16(keycode);
    return true;
}

bool is_activator_keycode(uint16_t keycode) {
    return (keycode == first_activator && first_activator != KC_NO) || (keycode == second_activator && second_activator != KC_NO);
}

void set_invisible_repeat_activator(uint16_t first, uint16_t second) {
    first_activator = first;
    second_activator = second;
}

bool process_invisible_repeat(uint16_t keycode, const keyrecord_t *record) {
#ifndef INVISIBLE_REPEAT_NO_TIMER
    int invisible_repeat_term = 40;
#ifdef INVISIBLE_REPEAT_TERM
    invisible_repeat_term = INVISIBLE_REPEAT_TERM;
#endif
#endif

    if (record->event.pressed) {
        if (is_activator_keycode(keycode)) {
#ifndef INVISIBLE_REPEAT_NO_TIMER
            bool is_within_term = timer && timer_elapsed(timer) <= invisible_repeat_term;
            timer = 0;
            if (is_within_term) {
                bool was_pressed = tap_code_invisible_repeat(last_pressed_keycode, record);
                last_pressed_keycode = KC_NO;
                return !was_pressed;
            }
#endif
#ifdef INVISIBLE_REPEAT_NO_TIMER
            bool was_pressed = tap_code_invisible_repeat(last_pressed_keycode, record);
            last_pressed_keycode = KC_NO;
            return !was_pressed;
#endif
        } else {
#ifndef INVISIBLE_REPEAT_NO_TIMER
            timer = timer_read();
#endif
            last_pressed_keycode = keycode;
        }
    } else {
        timer = 0;
        last_pressed_keycode = KC_NO;
    }
    return true;
}
