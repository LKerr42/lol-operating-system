#include <arch/x86_64/io.h>

static inline void io_wait() {
    __asm__ volatile (
        "outb %%al, $0x80"
        :
        : "a"(0)
    );
}

void io_outb(uint16_t port, uint8_t value) {
    __asm__ volatile (
        "outb %0, %1"
        :
        : "a"(value), "Nd"(port)
    );

    io_wait();
}

uint8_t io_inb(uint16_t port) {
    uint8_t value;

    __asm__ volatile (
        "inb %1, %0"
        : "=a"(value)
        : "Nd"(port)
    );

    io_wait();

    return value;
}

void io_outw(uint16_t port, uint16_t value) {
    __asm__ volatile (
        "outw %0, %1"
        :
        : "a"(value), "Nd"(port)
    );

    io_wait();
}

uint16_t io_inw(uint16_t port) {
    uint16_t value;

    __asm__ volatile (
        "inw %1, %0"
        : "=a"(value)
        : "Nd"(port)
    );

    io_wait();

    return value;
}