#include <mm/pmm.h>

#include <drivers/video/vga.h>

boot_info_t *boot_info;

extern char PAGE_SIZE;

static bitmap_info_t bitmap_info = {0};

static inline void __bitmap_set(uint8_t* bm, uint64_t pfn) {
    bm[pfn >> 3] |= (uint8_t)(1U << (pfn & 7));
}

static inline void __bitmap_clear(uint8_t* bm, uint64_t pfn) {
    bm[pfn >> 3] &= (uint8_t)~(1U << (pfn & 7));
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

    bitmap_info.map = mem_desc;
    bitmap_info.count_ptr = (uint64_t*)boot_info->memory_map_count;
    bitmap_info.page_size = (int)(uintptr_t)&PAGE_SIZE;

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


}

static void __init_bitmap() {
    __calculate_bitmap_ranges();


}

void init_PMM(boot_info_t *boot_info_ptr) {
    boot_info = boot_info_ptr;

    __init_bitmap();

    //vga_printf("%X\n", *(uint64_t*)boot_info->memory_map_count);
}
