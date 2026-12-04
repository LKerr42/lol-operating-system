#include <drivers/keyboard/keyboard.h>
#include <drivers/keyboard/ps2.h>

#include <drivers/video/vga.h>

#include <arch/x86_64/io.h>

#include <lib/string.h>

#define KEYBOARD_BUFFER_SIZE 128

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

static char keyboard_scancode_to_ascii(
    uint8_t scancode,
    int shift,
    int caps
) {
    char c = keyboard_map[scancode];

    if (is_alpha(c)) {
        if (shift ^ caps) {
            c -= ('a' - 'A');
        }
    }

    return c;
}

void keyboard_process_scancode(
    void (*handler)(uint8_t scancode), 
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
        // case 0x12: // Left shift
        //     keyboard_state.left_shift = !released;
        //     return;

        // case 0x59: // Right shift
        //     keyboard_state.right_shift = !released;
        //     return;

        // case 0x58: // Caps lock
        //     if (!released) {
        //         keyboard_state.caps_lock = !keyboard_state.caps_lock;
        //     }
        //     return;

        // case 0x66: //backspace
        //     if (!released) {
        //         out_form->removechar(out_form->context);
        //     }
        //     return;
        case 0xE0: //arrow coming
            if (!released) {
                keyboard_state.arrow_pending = !keyboard_state.arrow_pending;
            }
            
            return;
    }

    if (released) return;

    // if (keyboard_state.arrow_pending) {
    //     switch (scancode) {
    //         case 0x6B: //left arrow
    //             vga_set_cursor(VGA_CURSOR_LEFT);
    //             break;

    //         case 0x74: //right arrow
    //             vga_set_cursor(VGA_CURSOR_RIGHT);
    //             break;

    //         case 0x75: //up arrow, only for command scrolling
    //             //vga_set_cursor(VGA_CURSOR_UP);
    //             break;

    //         case 0x72: //down arrow, only for command scrolling
    //             //vga_set_cursor(VGA_CURSOR_DOWN);
    //             break;

    //         default:
    //             break;
    //     }

    //     return;
    // }

    //vga_printf("%X ", scancode);

    handler(scancode);

    return;

    // char c = keyboard_scancode_to_ascii(
    //     scancode,
    //     keyboard_state.left_shift || keyboard_state.right_shift,
    //     keyboard_state.caps_lock
    // );

    // if (c != 0) {
    //     out_form->putchar(c, out_form->context);
    // } else {
    //     vga_printf("%X ", scancode);

    //     return;
    // }

    // //temp
    // if (c == '\n') {
    //     vga_printf("@s > ");
    // }
}