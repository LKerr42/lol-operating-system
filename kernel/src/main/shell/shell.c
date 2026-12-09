#include <main/shell/shell.h>
#include <main/shell/commands.h>

#include <lib/stdio.h>

#include <drivers/video/vga.h>
#include <drivers/keyboard/keyboard.h>

#include <stdint.h>

static shell_input_t shell_input;

#define COMMAND_HISTORY_SIZE 128

static char command_history[COMMAND_HISTORY_SIZE][64];
static int command_history_cursor = 0;
static int command_history_limit = 0;

static char argv_buffer[2][64];
static char** argv_ptr;

static void welcome_message() {
    //vga_clear();

    vga_printf("lolOS Operating System\n");
    vga_printf("Version 0.1; Copyright (C) 2026 Liam Kerr\n");
    vga_printf("~~  This is free software, and you are welcome to redistribute it\n");
    vga_printf("~~  under certain conditions; type `show c' for details.\n");
    vga_printf("~~  This program comes with ABSOLUTELY NO WARRANTY; for details type `show w'\n\n");
    vga_printf("@s > ");
}

static void __clear_buffer() {
    memset(
        shell_input.buffer,
        0,
        256
    );

    shell_input.cursor = 0;
    shell_input.length = 0;
}

static void __clear_argv_buffer() {
    memset(
        argv_buffer,
        0,
        128
    );
}

static void shell_parse_input(char* input) {
    if (strcmpb(input, "")) {
        return;
    }

    int i = 0;

    while (!(input[i] == ' ' || input[i] == '\0')) {
        argv_buffer[0][i] = input[i];

        i++;
    }

    strcpy(argv_buffer[1], &input[i+1]);

    argv_ptr[0] = argv_buffer[0];
    argv_ptr[1] = argv_buffer[1];

    // vga_printf(
    //     "%s\n%s\n", 
    //     argv_buffer[0],
    //     argv_buffer[1]
    // );
    
    dispatch_command(2, argv_ptr);
}

static void shell_handle_char(char c) {
    switch (c) {
        case '\b': //backspace
            if (shell_input.cursor == 0) return;
            
            int i = shell_input.cursor - 1;
            while (shell_input.buffer[i] != '\0') {
                shell_input.buffer[i] = shell_input.buffer[i+1];
                i++;
            }

            shell_input.cursor--;
            shell_input.length--;

            vga_backspace(NULL);
            
            return;

        case '\t': //tab
            vga_printf("    ");
            return;
        
        case '\n':
            vga_putch(c);

            shell_parse_input(shell_input.buffer);

            if (!strcmpb(shell_input.buffer, "")) {
                command_history_limit = (command_history_limit + 1) % COMMAND_HISTORY_SIZE;
                memcpy(command_history[command_history_limit], shell_input.buffer, 64);
                command_history_cursor = command_history_limit;
            }

            //vga_printf(command_history[command_history_limit]);

            __clear_buffer();
            __clear_argv_buffer();

            //vga_printf(shell_input.buffer);

            vga_printf("@s > ");

            break;

        default:
            shell_input.buffer[shell_input.cursor] = c;
            shell_input.cursor++;
            shell_input.length++;

            vga_putch(c);

            break;
    }
}

static void __clear_input_line() {
    for (;;) {
        if (shell_input.length == 0) break;

        shell_input.cursor--;
        shell_input.length--;

        vga_backspace(NULL);
    }

    __clear_buffer();
    __clear_argv_buffer();
}

static void shell_handle_scancode(
    uint8_t scancode, 
    keyboard_state_t* keyboard_state_ptr
) {
    //handle modifier scancode
    if (scancode == 0x12 || scancode == 0x59 || scancode == 0x58) return;

    //handle arrows
    if (keyboard_state_ptr->arrow_pending) {
        switch (scancode) {
            case 0x6B: //left arrow
                if (shell_input.length != 0) {
                    vga_set_cursor(VGA_CURSOR_LEFT);
                    shell_input.cursor--;
                }

                break;

            case 0x74: //right arrow
                if (shell_input.cursor != shell_input.length) {
                    vga_set_cursor(VGA_CURSOR_RIGHT);
                    shell_input.cursor++;
                }

                break;

            case 0x75: //up arrow, only for command scrolling
                if (!(command_history_limit == 0 || command_history_cursor == 0)) {
                    //vga_printf("%s\n", command_history[command_history_cursor]);
                    __clear_input_line();

                    for (int i = 0; i < 64; i++) {
                        if (command_history[command_history_cursor][i] == 0) {
                            command_history_cursor = (command_history_cursor - 1) % COMMAND_HISTORY_SIZE;
                            return;
                        }

                        shell_handle_char(
                            command_history[command_history_cursor][i]
                        );
                    }
                }
                //vga_set_cursor(VGA_CURSOR_UP);
                break;

            case 0x72: //down arrow, only for command scrolling
                //__clear_input_line();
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
        shell_handle_char(c);
    } else {
        //vga_printf("%X ", scancode);
    }
}

int shell_main() {
    welcome_message();
    __clear_buffer();

    for (;;) {
        uint8_t scancode;

        while (keyboard_buffer_pop(&scancode)) {
            keyboard_process_scancode(shell_handle_scancode, scancode);
        }

        __asm__ volatile ("hlt");
    }
}