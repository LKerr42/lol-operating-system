#ifndef CPU_H
#define CPU_H

static inline void enable_interupts() {
    __asm__ volatile ("sti" ::: "memory");
}

#endif