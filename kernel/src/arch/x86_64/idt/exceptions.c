#include <arch/x86_64/idt/exceptions.h>
#include <drivers/video/vga.h>

#include <lib/stdio.h>

void cpu_exception_handler(
    const char *msg, 
    uint8_t vector,
    uint8_t err_code,
    uint64_t rip,
    uint64_t cs,
    uint64_t rflags
) {
    vga_set_std_format(BG_BLUE | TXT_LT_RED);

    printf("================ CPU EXCEPTION ================\n");

    printf("Execption: %s\n", msg);
    printf("Vector: %u\n", vector);
    printf("Error Code: 0x%X\n", err_code);
    printf("RIP: 0x%X\n", rip);
    printf("CS: 0x%X\n", cs);
    printf("RFLAGS: 0b%b\n", rflags);

    printf("================ SYSTEM HALTED ================\n");

    for (;;) {
        __asm__ volatile ("hlt");
    }
}