#include <drivers/video/vga.h>

static int cursor = 0;
static volatile char *vga = (char *)0xB8000;
static int standard_format = BG_BLUE | TXT_WHITE;

const output_format_t vga_output = {
    .putchar = vga_output_putchar,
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

// -- Escape Control handling -- //

static int control_enabled = 0;
static char control_command_buffer[16] = {0};

static void __wipe_control_cmd_buff() {
    memset(control_command_buffer, 0, 16);
}

static inline void __end_sequence() {
    control_enabled = 0;
    __wipe_control_cmd_buff();
}

static void __vga_handle_control_char(char c) {
    if (c == '[' || c == 0x1B) return; 
    
    chrcat(control_command_buffer, c);

    if (strcmpb(control_command_buffer, "m")) {
        __end_sequence();
    } else if (strcmpb(control_command_buffer, "2J")) {
        vga_clear();
        __end_sequence();
    } else if (strcmpb(control_command_buffer, "H")) {
        vga_set_cursor(0);
        __end_sequence();
    } else if (strcmpb(control_command_buffer, "C")) {
        vga_set_cursor(CURSOR_RIGHT);
        __end_sequence();
    } else if (strcmpb(control_command_buffer, "D")) {
        vga_set_cursor(CURSOR_LEFT);
        __end_sequence();
    }

    if (strlen(control_command_buffer) == 16) {
        __end_sequence();
    }
}

// ---------------------------- //
// -- STANDARD OUT FUNCTIONS -- //
// ---------------------------- //

static void __vga_place_char(char ch) {
    vga[cursor] = ch;
    vga[cursor+1] = standard_format;

    cursor += 2;
}

void vga_output_putchar(char c, void *context) {
    if (cursor >= VGA_MAX_CURSOR_POS) return;

    if (control_enabled) {
        __vga_handle_control_char(c);

        return;
    }

    if (c == 0x1B) {
        control_enabled = 1;
    } else if (c == '\n') {
        cursor += 160 - (cursor % 160);
    } else if (c == '\b') { 
        vga_backspace();
    } else {
        __vga_place_char(c);
    }

    __update_cursor();
}

void vga_backspace() { //TODO: add handling for backspacing into a new line
    int i = cursor - 2;
    while (vga[i] != '\0') {
        vga[i] = vga[i+2];
        i += 2;
    }

    cursor -= 2;

    __update_cursor();
}

void vga_clear() {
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

    vga_set_cursor(0);
}

void vga_set_cursor(int pos) {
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