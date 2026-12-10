#include <drivers/video/vga.h>

static int cursor = 0;
static volatile char *vga = (char *)0xB8000;
static int standard_format = BG_BLUE | TXT_WHITE;

const output_format_t vga_output = {
    .putchar = vga_output_putchar,
    .removechar = vga_backspace,
    .cursormove = vga_set_cursor,
    .clear = vga_clear,
    .context = NULL,
    .MAX_BUFFER_SIZE = (size_t)VGA_MAX_CURSOR_POS
};

static void __update_cursor() {
    __asm__ volatile (
        // Put cursor into BX
        "movw %w0, %%bx\n\t"

        // Low byte
        "movw $0x3D4, %%dx\n\t"
        "movb $0x0F, %%al\n\t"
        "outb %%al, %%dx\n\t"

        "movw $0x3D5, %%dx\n\t"
        "movb %%bl, %%al\n\t"
        "outb %%al, %%dx\n\t"

        // High byte
        "movw $0x3D4, %%dx\n\t"
        "movb $0x0E, %%al\n\t"
        "outb %%al, %%dx\n\t"

        "movw $0x3D5, %%dx\n\t"
        "movb %%bh, %%al\n\t"
        "outb %%al, %%dx\n\t"

        :
        : "r" (cursor>>1)
        : "rax", "rbx", "rdx"
    );
}

static void __remove_char(int pos) {
    vga[pos] = '\0';
    vga[pos+1] = standard_format;
}

[[deprecated("Use printf() instead.")]]
size_t vga_printf(const char *format, ...) {
    va_list args;

    va_start(args, format);

    size_t chars_written = 
        vformat(
            &vga_output,
            (size_t)4000,
            format,
            args
        );
    
    va_end(args);

    return chars_written;
}

[[deprecated("Use printf() instead.")]]
void vga_print(const char* msg, int frmt) {
    int msgIndx = 0;

    while (msg[msgIndx] != '\0')
    {
        if (msg[msgIndx] == '\n') {
            cursor += 160 - (cursor % 160);

            msgIndx++;
            continue;
        }

        vga[cursor] = msg[msgIndx];
        vga[cursor+1] = frmt;

        msgIndx++;
        cursor += 2;
    }
    __update_cursor();
}

[[deprecated("Use putchar() instead.")]]
void vga_printch(char *ch) {
    if (*ch == '\n') {
        cursor += 160 - (cursor % 160);
    } else {
        vga[cursor] = *ch;
        vga[cursor+1] = standard_format;

        cursor += 2;
    }

    __update_cursor();
}

[[deprecated("Use putchar() instead.")]]
void vga_putch(char ch) {
    if (ch == '\n') {
        cursor += 160 - (cursor % 160);
    } else {
        vga[cursor] = ch;
        vga[cursor+1] = standard_format;

        cursor += 2;
    }

    __update_cursor();
}

void vga_set_std_format(int new_format) {
    standard_format = new_format;
}

void vga_newline() {
    cursor += 160 - (cursor % 160);
}

// ---------------------------- //
// -- STANDARD OUT FUNCTIONS -- //
// ---------------------------- //

void vga_output_putchar(char c, void *context) {
    if (cursor >= VGA_MAX_CURSOR_POS) return;

    if (c == '\n') {
        cursor += 160 - (cursor % 160);
    } else {
        vga[cursor] = c;
        vga[cursor+1] = standard_format;

        cursor += 2;
    }

    __update_cursor();
}

void vga_backspace(void *context) { //TODO: add handling for backspacing into a new line
    int i = cursor - 2;
    while (vga[i] != '\0') {
        vga[i] = vga[i+2];
        i += 2;
    }

    cursor -= 2;

    __update_cursor();
}

void vga_clear(void *context) {
    for (int i = 0; i < 4000; i++) {
        if (i % 2 == 0) {
            memset(
                (void *)(vga + i), 
                (int)('\0'),
                1
            );
        } else {
            memset(
                (void *)(vga + i), 
                (int)(standard_format),
                1
            );
        }
    }

    vga_set_cursor(0, NULL);
}

void vga_set_cursor(int pos, void *context) {
    switch (pos) {
        case CURSOR_LEFT:
            cursor -= 2;
            break;

        case CURSOR_RIGHT:
            //if (vga[cursor+2] == '\0') return;
            cursor += 2;
            break;

        case CURSOR_UP:
            cursor -= 160;
            break;

        case CURSOR_DOWN:
            cursor += 160;
            break;

        default:
            cursor = pos;
            break;
    }

    __update_cursor();
}