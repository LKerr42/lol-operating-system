#ifndef PMM_H
#define PMM_H

#define E820_USABLE 1
//#define PAGE_SIZE 4096

#include <stdint.h>
#include <arch/x86_64/boot_data.h>

#include <mm/paging.h>

typedef struct {
    mem_info_entry_t *map;
    uint64_t *count_ptr;
    
    uint8_t *bitmap;
    uint64_t bitmap_size;

    uint64_t max_pfn;
    uint64_t reserved_start_addr; 
    uint64_t reserved_end_addr;
} bitmap_info_t;

void init_PMM(boot_info_t *boot_info_ptr);

#endif
