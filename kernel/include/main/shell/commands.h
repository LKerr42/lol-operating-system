#ifndef COMMANDS_H
#define COMMANDS_H

#include <lib/string.h>

typedef void (*shell_command_handler_t)(int argc, char **argv);

typedef struct {
    const char *name;
    const char* desc;
    shell_command_handler_t handler;
} shell_command_t;  

void command_lol(int argc, char **argv);
void command_help(int argc, char **argv);
void command_clear(int argc, char **argv);
void command_info(int argc, char **argv);

static const shell_command_t commands[] = {
    {"lol",   "lol",                        command_lol},
    {"help",  "Display available commands", command_help},
    {"clear", "Clear the screen",           command_clear},
    {"info",  "Display system information", command_info}
};

void dispatch_command(int argc, char **argv);

#endif
