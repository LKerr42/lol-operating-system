#ifndef STDIO_H
#define STDIO_H

#include <stdarg.h>
#include <stdint.h>

#include <lib/string.h>

#define CURSOR_LEFT     -1
#define CURSOR_RIGHT    -2
#define CURSOR_UP       -10
#define CURSOR_DOWN     -20

static const char keyboard_map[128] = {
    [0x1C] = 'a',
    [0x32] = 'b',
    [0x21] = 'c',
    [0x23] = 'd',
    [0x24] = 'e',
    [0x2B] = 'f',
    [0x34] = 'g',
    [0x33] = 'h',
    [0x43] = 'i',
    [0x3B] = 'j',
    [0x42] = 'k',
    [0x4B] = 'l',
    [0x3A] = 'm',
    [0x31] = 'n',
    [0x44] = 'o',
    [0x4D] = 'p',
    [0x15] = 'q',
    [0x2D] = 'r',
    [0x1B] = 's',
    [0x2C] = 't',
    [0x3C] = 'u',
    [0x2A] = 'v',
    [0x1D] = 'w',
    [0x22] = 'x',
    [0x35] = 'y',
    [0x1A] = 'z',

    [0x45] = '0', //)
    [0x16] = '1', //!
    [0x1E] = '2', //@
    [0x26] = '3', //#
    [0x25] = '4', //$
    [0x2E] = '5', //%
    [0x36] = '6', //^
    [0x3D] = '7', //&
    [0x3E] = '8', //*
    [0x46] = '9', //(

    [0x0E] = '`', //~

    [0x41] = ',', //<
    [0x49] = '.', //>
    [0x4A] = '/', //?
    [0x4C] = ';', //:
    [0x4E] = '-', //_

    [0x52] = '\'', //"
    [0x54] = '[', //{
    [0x55] = '=', //+
    [0x5B] = ']', //}
    [0x5D] = '\\', //|

    [0x29] = ' ',
    [0x5A] = '\n',
    [0x0D] = '\t',
    [0x66] = '\b'
};

static const char shift_keyboard_map[128] = {
    [0x45] = ')',
    [0x16] = '!',
    [0x1E] = '@',
    [0x26] = '#',
    [0x25] = '$',
    [0x2E] = '%',
    [0x36] = '^',
    [0x3D] = '&',
    [0x3E] = '*',
    [0x46] = '(',

    [0x0E] = '~', //~

    [0x41] = '<', //<
    [0x49] = '>', //>
    [0x4A] = '?', //?
    [0x4C] = ':', //:
    [0x4E] = '_', //_

    [0x52] = '"', //"
    [0x54] = '{', //{
    [0x55] = '+', //+
    [0x5B] = '}', //}
    [0x5D] = '|', //|
};

char scancode_to_ascii(
    uint8_t scancode,
    int shift,
    int caps
);

void init_stdout();

int snprintf(char* dest, size_t size, const char *format, ...);
int vsnprintf(char* dest, size_t size, const char *format, va_list ap);

int printf(const char *format, ...);
void putchar(int c);
void removechar();

void stdout_movecursor(int pos);
void stdout_clear();

#endif