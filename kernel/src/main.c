#include <drivers/video/vga.h>

#include <arch/x86_64/boot_data.h>
#include <arch/x86_64/gdt.h>
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/pic.h>

void kernel_main(boot_info_t *boot_info) {
    vga_printf("lolOS Operating System\n");
    vga_printf("Version 0.1, Copyright (C) 2026 Liam Kerr\n");
    vga_printf("~   This is free software, and you are welcome to redistribute it\n");
    vga_printf("~   under certain conditions; type `show c' for details.\n");
    vga_printf("~   This program comes with ABSOLUTELY NO WARRANTY; for details type `show w'\n\n");
    vga_printf("@s > ");

    init_GDT();
    init_IDT();

    remap_PIC();

    for (;;) {
        __asm__ volatile ("hlt");
    }
}