#include <lib/stdio.h>

char scancode_to_ascii(
    uint8_t scancode,
    int shift,
    int caps
) {
    char c = keyboard_map[scancode];

    if (is_alpha(c)) {
        if (shift ^ caps) {
            c -= ('a' - 'A');
        }
    }

    return c;
}