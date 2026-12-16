#ifndef PAGING_H
#define PAGING_H

#include <arch/x86_64/cpu/cpu.h>

// -- CONSTANTS -- //

#define PAGE_SIZE  4096ULL
#define PAGE_SHIFT 12

#define PAGE_PRESENT  (1ULL << 0)
#define PAGE_WRITABLE (1ULL << 1)
//#define PAGE_USER     (1ULL << 2)

#define PAGE_PWT      (1ULL << 3)
#define PAGE_PCD      (1ULL << 4)
//#define PAGE_HUGE     (1ULL << 7)
#define PAGE_GLOBAL   (1ULL << 8)
//#define PAGE_NX       (1ULL << 63)

// --  MACROS -- //

#define PML4_INDEX(va) (((va) >> 39) & 0x1FF)
#define PDPT_INDEX(va) (((va) >> 30) & 0x1FF)
#define PD_INDEX(va)   (((va) >> 21) & 0x1FF)
#define PT_INDEX(va)   (((va) >> 12) & 0x1FF)

#define PAGE_OFFSET(va) ((va) & 0xFFF)

// -- FUNCTIONS -- //

static inline uint64_t *phys_to_table_ptr(uint64_t phys)
{
    return (uint64_t *)phys;
}

int paging_is_mapped(uint64_t virtual_address);

int paging_get_physical_address(
    uint64_t virtual_address,
    uint64_t* physical_address
);

#endif