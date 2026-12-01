#include <drivers/video/vga.h>
#include <drivers/keyboard/ps2.h>
#include <drivers/keyboard/keyboard.h>

#include <arch/x86_64/boot_data.h>
//#include <arch/x86_64/cpu/cpu.h>
#include <arch/x86_64/gdt.h>
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/pic.h>

//#include <arch/x86_64/io.h>

extern output_format_t vga_output;

void kernel_main(boot_info_t *boot_info) {
    vga_printf("lolOS Operating System\n");
    vga_printf("Version 0.1; Copyright (C) 2026 Liam Kerr\n");
    vga_printf("~~  This is free software, and you are welcome to redistribute it\n");
    vga_printf("~~  under certain conditions; type `show c' for details.\n");
    vga_printf("~~  This program comes with ABSOLUTELY NO WARRANTY; for details type `show w'\n\n");
    vga_printf("@s > ");

    init_GDT();
    init_IDT();

    remap_PIC();

    init_PS2();

    __asm__ volatile ("sti" ::: "memory"); //sti();

    for (;;) {
        uint8_t scancode;

        while (keyboard_buffer_pop(&scancode)) {
            keyboard_process_scancode(&vga_output, scancode);
        }

        __asm__ volatile ("hlt");
    }
}