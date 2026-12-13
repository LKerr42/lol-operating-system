#include <lib/stdio/format.h>
#include <lib/stdio/number.h>

int vformat(output_format_t *out_format, size_t size, const char *format, va_list ap) {
    size_t written = 0;

    while (*format) {
        if (*format == '%') {
            // skip formating char
            format++;

            char buffer[32];
            int fl_precision = 0, i = 0;
            int prefix = 0;

            if (*format == '#') {
                prefix = 1;
                format++;
            }

            switch (*format) {
                case '%':
                    output_char(out_format, '%');
                    written++;

                    break;
                    
                case 'd':
                case 'i':
                    int_to_string(
                        buffer,
                        va_arg(ap, int),
                        10,
                        0
                    );

                    if (prefix && (buffer[0] != '-')) {
                        written += output_char(out_format, '+');
                    }

                    written +=
                        output_string(out_format, buffer);
                    break;
                case 'u':
                    int_to_string(
                        buffer,
                        va_arg(ap, unsigned int),
                        10,
                        0
                    );

                    written +=
                        output_string(out_format, buffer);
                    break;
                case 'p':
                case 'x':
                case 'X':
                    int_to_string(
                        buffer,
                        va_arg(ap, unsigned int),
                        16,
                        (int)(*format == 'X')
                    );

                    if (prefix || *format == 'p') {
                        written +=
                            output_string(out_format, "0x");
                    }

                    written +=
                        output_string(out_format, buffer);
                    break;
                case 'B':
                case 'b':
                    int_to_string(
                        buffer,
                        va_arg(ap, unsigned int),
                        2,
                        0
                    );

                    if (prefix) {
                        written +=
                            output_string(out_format, "0b");
                    }

                    written +=
                        output_string(out_format, buffer);
                    break;
                case 'F':
                case 'f':
                    float_to_string(
                        buffer,
                        va_arg(ap, double),
                        3
                    );

                    if (prefix && (buffer[0] != '-')) {
                        written += output_char(out_format, '+');
                    }

                    written +=
                        output_string(out_format, buffer);
                    break;
                case '.': 
                    //skip '.'
                    format++;

                    while (is_numeric(*format)) {
                        fl_precision *= (10 * i);
                        fl_precision += (int)(*format - '0');
                        i++;
                        format++;
                    }

                    float_to_string(
                        buffer,
                        va_arg(ap, double),
                        fl_precision
                    );

                    if (prefix && (buffer[0] != '-')) {
                        written += output_char(out_format, '+');
                    }

                    written +=
                        output_string(out_format, buffer);
                    break;
                case 'c':
                    written +=
                        output_char(out_format, va_arg(ap, int));
                    break;
                case 's':
                    written +=
                        output_string(out_format, va_arg(ap, char*));
                    break;
                default:
                    break;
            }
                
            // Handle malformed trailing '%'.
            if (*format == '\0') {
                break;
            }
        } else {
            output_char(out_format, *format);
            written++;
        }

        if (written >= size) {
            return written;
        }

        format++;
    }

    return written;
}

int output_char(output_format_t *out_form, char c)
{
    out_form->putchar(c, out_form->context);

    return 1;
}

int output_string(output_format_t *out_form, const char *str)
{
    int written = 0;

    while (*str) {
        written += 
            output_char(out_form, *str);
        str++;
    }

    return written;
}

void buffer_putch(char c, void *context) {
    buffer_output_t *out = (buffer_output_t*)context;

    if (out->size > 0 && out->written < out->size - 1) {
        out->dest[out->written] = c;
        out->written++;
    }

    out->total++;
}