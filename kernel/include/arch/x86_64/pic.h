#ifndef PIC_H
#define PIC_H

#include <stdint.h>

#define PIC1_COMMAND 0x20
#define PIC1_DATA 0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA 0xA1

#define PIC1_OFFSET 0x20
#define PIC2_OFFSET 0x28

#define PIC_EOI 0x20

#define ICW1_INIT 0x11
#define ICW4_8086 0x01

void remap_PIC();
void pic_send_eoi(uint8_t irq);
void pic_unmask(uint8_t interupt_line);

#endif