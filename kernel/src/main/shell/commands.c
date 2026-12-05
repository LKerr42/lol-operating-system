#include <main/shell/commands.h>
#include <drivers/video/vga.h>

void command_lol(int argc, char **argv) {
    vga_printf("lol\n");
}

void command_help(int argc, char **argv) {

}

void command_clear(int argc, char **argv) {

}

void command_info(int argc, char **argv) {

}

static void __unknown_command(char* title) {
    vga_printf("'%s' is not recognised as a command; please try again.\n", title);
}

void dispatch_command(int argc, char **argv) {
    int i = 0;
    
    for (;;) {
        if (strcmpb(commands[i].name, argv[0])) {
            commands[i].handler(argc, argv);
            return;
        }

        i++;

        if (i >= sizeof(commands) / sizeof(shell_command_t)) {
            break;
        }
    }

    __unknown_command(argv[0]);
}