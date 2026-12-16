#include <mm/pmm.h>
#include <lib/stdio.h>

boot_info_t *boot_info;

extern char BITMAP_PTR;

static bitmap_info_t bitmap_info = {0};

static inline void __bitmap_set(uint8_t* bm, uint64_t pfn) {
    uint64_t byte_index = pfn / 8;
    uint8_t bit_index = pfn % 8;

    bm[byte_index] |= (1 << bit_index);  // Mark used
}

static inline void __bitmap_clear(uint8_t* bm, uint64_t pfn) {
    uint64_t byte_index = pfn / 8;
    uint8_t bit_index = pfn % 8;

    bm[byte_index] &= ~(1 << bit_index); // Mark free
}

static void __sort_by_address(mem_info_entry_t *map, int n) {
    for (int i = 1; i < n; i++) {
        mem_info_entry_t key = map[i];
        int j = i - 1;

        // Shift elements with a greater score to the right
        while (j >= 0 && map[j].base_address > key.base_address) {
            map[j + 1] = map[j];
            j--;
        }
        map[j + 1] = key;
    }
}

static void __calculate_bitmap_ranges() {
    //volatile boot_info_t *boot_info = (volatile boot_info_t *)&BOOT_INFO_ADDR;
    mem_info_entry_t *mem_desc = (mem_info_entry_t*)boot_info->memory_map_address;

    //set info values
    bitmap_info.map = mem_desc;
    bitmap_info.count_ptr = (uint64_t*)boot_info->memory_map_count;

    bitmap_info.reserved_start_addr = boot_info->kernel_address;
    bitmap_info.reserved_end_addr = boot_info->kernel_address + boot_info->reserved_mem_size;

    bitmap_info.bitmap = (uint8_t*)(uintptr_t)&BITMAP_PTR;

    //clear empty entries
    for (int i = 0; i < *bitmap_info.count_ptr; i++) {
        if (bitmap_info.map[i].length == 0) {
            for (int j = 0; j < *bitmap_info.count_ptr - i; j++) {
                bitmap_info.map[j] = bitmap_info.map[j+1];
            }

            *bitmap_info.count_ptr -= 1;
        }
    }

    //remove mangled entries
    *bitmap_info.count_ptr -= 2;

    __sort_by_address(bitmap_info.map, *bitmap_info.count_ptr);

    //find max pfn
    size_t max_address;

    for (int i = 0; i < *bitmap_info.count_ptr; i++) {
        if (bitmap_info.map[i].type != E820_USABLE) continue;

        size_t end_addr = bitmap_info.map[i].base_address + bitmap_info.map[i].length;

        if (end_addr > max_address) {
            max_address = end_addr;
        }
    }

    bitmap_info.max_pfn = (max_address + PAGE_SIZE - 1) >> 12;

    //printf("%i\n", bitmap_info.max_pfn / 8);
}

static void __init_bitmap() {
    __calculate_bitmap_ranges();

    bitmap_info.bitmap_size = (bitmap_info.max_pfn + 7) / 8;

    //set all bits to unavailable at first
    memset(bitmap_info.bitmap, 0xFF, bitmap_info.bitmap_size);

    // bitmap_info.bitmap[0] = 0xFC;

    // printf("%#X\n", bitmap_info.bitmap[0]);

   // __bitmap_clear(bitmap_info.bitmap, 0);

    //mark useable frames as free
    for (size_t i = 0; i < boot_info->memory_map_count; i++) {
        if (bitmap_info.map[i].type != E820_USABLE || bitmap_info.map[i].length == 0) {
            continue;
        }

        uint64_t start_pfn = (bitmap_info.map[i].base_address + PAGE_SIZE - 1) / PAGE_SIZE;
        uint64_t end_pfn   = (bitmap_info.map[i].base_address + bitmap_info.map[i].length) / PAGE_SIZE;

        if (end_pfn > bitmap_info.max_pfn) {
            end_pfn = bitmap_info.max_pfn;
        }
        for (uint64_t pfn = start_pfn; pfn < end_pfn; pfn++) {
            __bitmap_clear(bitmap_info.bitmap, pfn);
        }
    }

    //remark kernel 
    uint64_t reserved_start_pfn = bitmap_info.reserved_start_addr / PAGE_SIZE;
    uint64_t reserved_end_pfn   = (bitmap_info.reserved_end_addr + PAGE_SIZE - 1) / PAGE_SIZE;

    if (reserved_end_pfn > bitmap_info.max_pfn) {
        reserved_end_pfn = bitmap_info.max_pfn;
    }

    for (uint64_t pfn = reserved_start_pfn; pfn < reserved_end_pfn; pfn++) {
        __bitmap_set(bitmap_info.bitmap, pfn);
    }
}

void init_PMM(boot_info_t *boot_info_ptr) {
    boot_info = boot_info_ptr;

    __init_bitmap();

    //printf("%X\n", *(uint64_t*)boot_info->memory_map_count);
}
