#include <lib/stdio.h>
#include <lib/stdio/format.h>

#include <drivers/video/vga.h>

#include <stdarg.h>

static output_format_t *stdout = &vga_output;

void init_stdout() {
    //stdout = &vga_output;
}

int printf(const char *format, ...) {
    va_list args;

    va_start(args, format);

    size_t chars_written = 
        vformat(
            stdout,
            stdout->MAX_BUFFER_SIZE,
            format,
            args
        );
    
    va_end(args);

    return chars_written;
}

void putchar(int c) {
    stdout->putchar(c, stdout->context);
}

void removechar() {
    stdout->removechar(stdout->context);
}

void stdout_movecursor(int pos) {
    stdout->cursormove(pos, stdout->context);
}

void stdout_clear() {
    stdout->clear(stdout->context);
}