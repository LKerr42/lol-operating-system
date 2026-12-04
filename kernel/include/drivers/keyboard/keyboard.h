#ifndef KEYBOAD_H
#define KEYBOAD_H

#include <stdint.h>

#include <lib/stdio/format.h>

static const char keyboard_map[128] = {
    [0x1C] = 'a',
    [0x32] = 'b',
    [0x21] = 'c',
    [0x23] = 'd',
    [0x24] = 'e',
    [0x2B] = 'f',
    [0x34] = 'g',
    [0x33] = 'h',
    [0x43] = 'i',
    [0x3B] = 'j',
    [0x42] = 'k',
    [0x4B] = 'l',
    [0x3A] = 'm',
    [0x31] = 'n',
    [0x44] = 'o',
    [0x4D] = 'p',
    [0x15] = 'q',
    [0x2D] = 'r',
    [0x1B] = 's',
    [0x2C] = 't',
    [0x3C] = 'u',
    [0x2A] = 'v',
    [0x1D] = 'w',
    [0x22] = 'x',
    [0x35] = 'y',
    [0x1A] = 'z',

    [0x45] = '0',
    [0x16] = '1',
    [0x1E] = '2',
    [0x26] = '3',
    [0x25] = '4',
    [0x2E] = '5',
    [0x36] = '6',
    [0x3D] = '7',
    [0x3E] = '8',
    [0x46] = '9',

    [0x29] = ' ',
    [0x5A] = '\n',
};

typedef struct {
    int break_pending;
    int arrow_pending;

    int left_shift;
    int right_shift;
    int caps_lock; 
} keyboard_state_t;

static keyboard_state_t keyboard_state;

void keyboard_process_scancode(
    void (*handler)(uint8_t scancode), 
    uint8_t scancode
);

void keyboard_irq_handler();
int keyboard_buffer_pop(uint8_t *scancode_ptr);

#endif
