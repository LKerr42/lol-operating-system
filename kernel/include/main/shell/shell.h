#ifndef SHELL_H
#define SHELL_H

#include <lib/string.h>

typedef struct {
    char buffer[256];
    size_t length;
    size_t cursor;
} shell_input_t;

typedef struct {
    int exit_code;
    int exit_flag;
} shell_state_t;

int shell_main();

#endif