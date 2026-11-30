#ifndef IO_H_
#define IO_H_

#include <stdint.h>

void io_outb(uint16_t port, uint8_t value);
uint8_t io_inb(uint16_t port);

void io_wait();


#endif
