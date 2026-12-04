#include <drivers/keyboard/keyboard.h>
#include <drivers/keyboard/ps2.h>

#include <drivers/video/vga.h>

#include <arch/x86_64/io.h>

#include <lib/string.h>

#define KEYBOARD_BUFFER_SIZE 128

static keyboard_state_t keyboard_state;

static uint8_t keyboard_buffer[KEYBOARD_BUFFER_SIZE];

static volatile uint16_t buffer_write = 0;
static volatile uint16_t buffer_read = 0;

int keyboard_buffer_pop(uint8_t *scancode_ptr) {
    if (buffer_read == buffer_write) {
        return 0; // Buffer empty
    }

    *scancode_ptr = keyboard_buffer[buffer_read];

    buffer_read = (buffer_read + 1) % KEYBOARD_BUFFER_SIZE;

    return 1;
}

static void keyboard_buffer_push(uint8_t scancode) {
    uint16_t next = (buffer_write + 1) % KEYBOARD_BUFFER_SIZE;

    if (next != buffer_read) {
        keyboard_buffer[buffer_write] = scancode;
        buffer_write = next;
    }
} 

void keyboard_irq_handler() {
    uint8_t status = io_inb(0x64);

    if (status & PS2_STATUS_OUTPUT_FULL) {
        uint8_t scancode = io_inb(0x60);

        keyboard_buffer_push(scancode);
    }
}

void keyboard_process_scancode(
    void (*handler)(uint8_t scancode, keyboard_state_t* keyboard_state_ptr),
    uint8_t scancode
) {
    if (scancode == 0xF0) {
        keyboard_state.break_pending = 1;
        return;
    }

    int released = keyboard_state.break_pending;
    keyboard_state.break_pending = 0;

    //handle modifiers
    switch (scancode) {
        case 0x12: // Left shift
            keyboard_state.left_shift = !released;
            break;

        case 0x59: // Right shift
            keyboard_state.right_shift = !released;
            break;

        case 0x58: // Caps lock
            if (!released) {
                keyboard_state.caps_lock = !keyboard_state.caps_lock;
            }
            break;

        case 0xE0: //arrow coming
            if (!released) {
                keyboard_state.arrow_pending = !keyboard_state.arrow_pending;
            }
            
            return;
    }

    if (released) return;

    handler(scancode, &keyboard_state);

    return;
}