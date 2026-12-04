#ifndef KEYBOAD_H
#define KEYBOAD_H

#include <stdint.h>

typedef struct {
    int break_pending;
    int arrow_pending;
    int released;

    int left_shift;
    int right_shift;
    int caps_lock; 
} keyboard_state_t;

void keyboard_process_scancode(
    void (*handler)(uint8_t scancode, keyboard_state_t* keyboard_state_ptr), 
    uint8_t scancode
);

void keyboard_irq_handler();
int keyboard_buffer_pop(uint8_t *scancode_ptr);

#endif
