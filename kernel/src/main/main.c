#include <drivers/keyboard/ps2.h>
//#include <drivers/keyboard/keyboard.h>

#include <arch/x86_64/boot_data.h>
#include <arch/x86_64/cpu/cpu.h>
#include <arch/x86_64/gdt.h>
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/pic.h>

#include <main/shell/shell.h>
#include <lib/stdio.h>

#include <mm/pmm.h>

//#include <arch/x86_64/io.h>

//extern output_format_t vga_output;

void kernel_main(boot_info_t *boot_info_ptr) {
    //init tables
    init_GDT();
    init_IDT();

    //init keybaord
    remap_PIC();
    init_PS2();

    //init state
    enable_interupts();

    //initalise memory managment
    init_PMM(boot_info_ptr);

    //call shell and handle exit
    int shell_exit_code =
            shell_main();

    printf("Shell exited with code: %i\n", shell_exit_code);

    // halt
    for (;;) {
        __asm__ volatile ("hlt");
    }
}