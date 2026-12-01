#include <arch/x86_64/pic.h>
#include <arch/x86_64/io.h>

void remap_PIC() {
    uint8_t a1 = io_inb(PIC1_DATA);
    uint8_t a2 = io_inb(PIC2_DATA);

    //begin config
    io_outb(PIC1_COMMAND, ICW1_INIT);
    io_outb(PIC2_COMMAND, ICW1_INIT);
    

    //config offsets
    io_outb(PIC1_DATA, PIC1_OFFSET);
    io_outb(PIC2_DATA, PIC2_OFFSET);
    

    //config master/slave relationship
    io_outb(PIC1_DATA, 0x04);
    io_outb(PIC2_DATA, 0x02);
    

    //set 8086 mode
    io_outb(PIC1_DATA, ICW4_8086);
    io_outb(PIC2_DATA, ICW4_8086);
    

    //mask every IRQ not needed
    io_outb(PIC1_DATA, 0xFD); //0xFD or 0xFC
    io_outb(PIC2_DATA, 0xFF);
}

void pic_send_eoi(uint8_t irq) {
    if (irq >= 8) {
        io_outb(PIC2_COMMAND, PIC_EOI);
    }

    io_outb(PIC1_COMMAND, PIC_EOI);
}

void pic_unmask(uint8_t interupt_line) {
    uint8_t master_pic_bit = 2;

    uint8_t master_port = PIC1_DATA;
    uint8_t master_mask = io_inb(master_port);

    if (interupt_line < 8) { //if true, interupt line falls in master pic
        master_pic_bit = interupt_line;
    } 

    master_mask &= ~(1 << master_pic_bit);
    io_outb(master_port, master_mask);
    

    if (interupt_line > 7) { //if true, interupt line falls in slave pic
        uint8_t port = PIC2_DATA;
        uint8_t mask = io_inb(port);
        

        mask &= ~(1 << (interupt_line - 8));

        io_outb(port, mask);
        
    }
}