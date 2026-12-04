#include <drivers/video/vga.h>
#include <drivers/keyboard/ps2.h>
#include <drivers/keyboard/keyboard.h>

#include <arch/x86_64/boot_data.h>
//#include <arch/x86_64/cpu/cpu.h>
#include <arch/x86_64/gdt.h>
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/pic.h>

#include <main/shell/shell.h>

//#include <arch/x86_64/io.h>

extern output_format_t vga_output;

void kernel_main(boot_info_t *boot_info) {
    init_GDT();
    init_IDT();

    remap_PIC();

    init_PS2();

    __asm__ volatile ("sti" ::: "memory"); //sti();

    shell_main();
}