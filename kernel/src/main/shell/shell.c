#include <main/shell/shell.h>
#include <main/shell/commands.h>

#include <lib/stdio.h>

#include <drivers/keyboard/keyboard.h>

#include <stdint.h>

static shell_input_t shell_input;

shell_state_t shell_state = {0};

#define COMMAND_HISTORY_SIZE 128

static char command_history[COMMAND_HISTORY_SIZE][64];
static int command_history_cursor = 0;
static int command_history_limit = 0;

static char argv_buffer[2][64];
static char** argv_ptr;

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

            putchar(c);
            
            return;

        case '\t': //tab
            printf("    ");
            return;
        
        case '\n':
            putchar(c);

            shell_parse_input(shell_input.buffer);

            if (!strcmpb(shell_input.buffer, "")) {
                command_history_limit = (command_history_limit + 1) % COMMAND_HISTORY_SIZE;
                memcpy(command_history[command_history_limit], shell_input.buffer, 64);
                command_history_cursor = command_history_limit;
            }

            __clear_buffer();
            __clear_argv_buffer();

            if (!shell_state.exit_flag) {
                printf("@s > ");
            }

            break;

        default:
            shell_input.buffer[shell_input.cursor] = c;
            shell_input.cursor++;
            shell_input.length++;

            putchar(c);

            break;
    }
}

static void __clear_input_line() {
    for (;;) {
        if (shell_input.length == 0) break;

        shell_input.cursor--;
        shell_input.length--;

        putchar('\b');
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
                    //stdout_movecursor(CURSOR_LEFT);
                    printf("\x1b[D");

                    shell_input.cursor--;
                }

                break;

            case 0x74: //right arrow
                if (shell_input.cursor != shell_input.length) {
                    //stdout_movecursor(CURSOR_RIGHT);
                    printf("\x1b[C");
                    shell_input.cursor++;
                }

                break;

            case 0x75: //up arrow, only for command scrolling
                if (!(command_history_limit == 0 || command_history_cursor == 0)) {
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
                break;

            case 0x72: //down arrow, only for command scrolling
                //__clear_input_line();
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
        //printf("%X ", scancode);
    }
}

static void __welcome_message() {
    //stdout_clear();

    printf("Liam Kerr's LoL Operating System\n");
    printf("Version 0.1; Copyright (C) 2026 Liam Kerr\n");
    printf("~~  This is free software, and you are welcome to redistribute it\n");
    printf("~~  under certain conditions; type `show c' for details.\n");
    printf("~~  This program comes with ABSOLUTELY NO WARRANTY; for details type `show w'\n\n");
    printf("@s > ");
}

int shell_main() {
    __welcome_message();
    __clear_buffer();

    for (;;) {
        uint8_t scancode;

        while (keyboard_buffer_pop(&scancode)) {
            keyboard_process_scancode(shell_handle_scancode, scancode);
        }

        if (shell_state.exit_flag) {
            return shell_state.exit_code;
        }

        __asm__ volatile ("hlt");
    }
}