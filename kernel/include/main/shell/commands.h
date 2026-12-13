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

void command_sysinfo(int argc, char **argv);
void command_bootinfo(int argc, char **argv);

void command_welcome(int argc, char **argv);

void command_echo(int argc, char **argv);
void command_show(int argc, char **argv);

void command_exit(int argc, char **argv);
void command_bye(int argc, char **argv);

static const shell_command_t commands[] = {
    {"lol",      "lol",                                 command_lol},
    {"help",     "Display available commands",          command_help},
    {"clear",    "Clear the screen",                    command_clear},
    {"welcome",  "Print welcome message",               command_welcome},
    {"sysinfo",  "Display system information",          command_sysinfo},
    {"bootinfo", "Display boot information",            command_bootinfo},
    {"show",     "Display copyright or warrant info",   command_show},
    {"echo",     "Print supplied string",               command_echo},
    {"exit",     "Exit the shell with supplied code",   command_exit},
    {"bye",      "Shut down the system",                command_bye}
};

void dispatch_command(int argc, char **argv);

#endif
