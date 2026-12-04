#ifndef COMMANDS_H
#define COMMANDS_H

typedef void (*shell_command_handler_t)(int argc, char **argv);

typedef struct {
    const char *name;
    const char* desc;
    shell_command_handler_t handler;
} shell_command_t;  

// static void command_lol(int argc, char **argv);
// static void command_help(int argc, char **argv);
// static void command_clear(int argc, char **argv);
// static void command_echo(int argc, char **argv);
// static void command_info(int argc, char **argv);
// static void command_show(int argc, char **argv);

// static const shell_command_t commands[] = {
//     {"lol",   "lol",                        command_help},
//     {"help",  "Display available commands", command_help},
//     {"clear", "Clear the screen",           command_clear},
//     {"echo",  "Print supplied text",        command_echo},
//     {"info",  "Display system information", command_info},
//     {"show",  "args: 'c', 'w'; Display copyright/warranty info", command_show},
// };

#endif
