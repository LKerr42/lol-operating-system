#include <main/shell.h>

#include <drivers/video/vga.h>
#include <drivers/keyboard/keyboard.h>

static void welcome_message() {
    vga_printf("lolOS Operating System\n");
    vga_printf("Version 0.1; Copyright (C) 2026 Liam Kerr\n");
    vga_printf("~~  This is free software, and you are welcome to redistribute it\n");
    vga_printf("~~  under certain conditions; type `show c' for details.\n");
    vga_printf("~~  This program comes with ABSOLUTELY NO WARRANTY; for details type `show w'\n\n");
    vga_printf("@s > ");
}

void shell_handle_scancode(uint8_t scancode) {
    vga_printf("%X ", scancode);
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