#include <arch/x86_64/cpu/cpu.h>

inline void sti() {
    __asm__ volatile ("sti" ::: "memory");
} 