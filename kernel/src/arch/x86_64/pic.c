#include <arch/x86_64/pic.h>
#include <arch/x86_64/io.h>

void remap_PIC() {
    uint8_t a1 = io_inb(PIC1_DATA);
    uint8_t a2 = io_inb(PIC2_DATA);

    //begin config
    io_outb(PIC1_COMMAND, ICW1_INIT);
    io_wait();
    io_outb(PIC2_COMMAND, ICW1_INIT);
    io_wait();

    //config offsets
    io_outb(PIC1_DATA, PIC1_OFFSET);
    io_wait();
    io_outb(PIC2_DATA, PIC2_OFFSET);
    io_wait();

    //config master/slave relationship
    io_outb(PIC1_DATA, 0x04);
    io_wait();
    io_outb(PIC2_DATA, 0x02);
    io_wait();

    //set 8086 mode
    io_outb(PIC1_DATA, ICW4_8086);
    io_wait();
    io_outb(PIC2_DATA, ICW4_8086);
    io_wait();

    //mask every IRQ not needed
    io_outb(PIC1_DATA, 0xFC); //0xFE
    io_wait();
    io_outb(PIC2_DATA, 0xFF);
}

void pic_send_eoi(uint8_t irq) {
    if (irq >= 8) {
        io_outb(PIC2_COMMAND, PIC_EOI);
    }

    io_outb(PIC1_COMMAND, PIC_EOI);
}