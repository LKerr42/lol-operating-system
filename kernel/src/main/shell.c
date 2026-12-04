#include <main/shell.h>
#include <lib/stdio.h>

#include <drivers/video/vga.h>
#include <drivers/keyboard/keyboard.h>

#include <stdint.h>

static void welcome_message() {
    vga_printf("lolOS Operating System\n");
    vga_printf("Version 0.1; Copyright (C) 2026 Liam Kerr\n");
    vga_printf("~~  This is free software, and you are welcome to redistribute it\n");
    vga_printf("~~  under certain conditions; type `show c' for details.\n");
    vga_printf("~~  This program comes with ABSOLUTELY NO WARRANTY; for details type `show w'\n\n");
    vga_printf("@s > ");
}

static void shell_handle_scancode(
    uint8_t scancode, 
    keyboard_state_t* keyboard_state_ptr
) {
    //handle modifier scancode
    switch (scancode) {
        case 0x12: // Left shift
            return;

        case 0x59: // Right shift
            return;

        case 0x58: // Caps lock
            return;

        case 0x66: //backspace
            vga_backspace(NULL);
            
            return;

        case 0xD:
            vga_printf("    ");
            return;
    }

    //handle arrows
    if (keyboard_state_ptr->arrow_pending) {
        switch (scancode) {
            case 0x6B: //left arrow
                vga_set_cursor(VGA_CURSOR_LEFT);
                break;

            case 0x74: //right arrow
                vga_set_cursor(VGA_CURSOR_RIGHT);
                break;

            case 0x75: //up arrow, only for command scrolling
                //vga_set_cursor(VGA_CURSOR_UP);
                break;

            case 0x72: //down arrow, only for command scrolling
                //vga_set_cursor(VGA_CURSOR_DOWN);
                break;

            default:
                break;
        }

        return;
    }

    char c = scancode_to_ascii(
        scancode,
        keyboard_state_ptr->left_shift || keyboard_state_ptr->right_shift,
        keyboard_state_ptr->caps_lock
    );

    if (c != 0) {
        vga_putch(c);
    } else {
        vga_printf("%X ", scancode);

        return;
    }

    //temp
    if (c == '\n') {
        vga_printf("@s > ");
    }
}

int shell_main() {
    welcome_message();

    for (;;) {
        uint8_t scancode;

        while (keyboard_buffer_pop(&scancode)) {
            keyboard_process_scancode(shell_handle_scancode, scancode);
        }

        __asm__ volatile ("hlt");
    }
}