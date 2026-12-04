#ifndef SHELL_H
#define SHELL_H

#include <lib/string.h>

typedef struct {
    char buffer[256];
    size_t length;
    size_t cursor;
} shell_input_t;

int shell_main();

#endif