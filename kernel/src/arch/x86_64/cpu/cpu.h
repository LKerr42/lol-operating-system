#ifndef CPU_H
#define CPU_H

#include <stdint.h>

static inline void enable_interupts() {
    __asm__ volatile ("sti" ::: "memory");
}

static inline uint64_t read_cr3()
{
    uint64_t value;

    asm volatile (
        "mov %%cr3, %0"
        : "=r"(value)
    );

    return value;
}

#endif