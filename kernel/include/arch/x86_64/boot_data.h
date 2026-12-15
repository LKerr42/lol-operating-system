#ifndef BOOT_DATA_H
#define BOOT_DATA_H

#include <stdint.h>

typedef struct {
    uint8_t boot_drive;
    uint8_t padding[7];

    uint64_t memory_map_address;
    uint64_t memory_map_count;

    uint64_t kernel_address;
    uint64_t kernel_size;

    uint64_t reserved_mem_size;
}__attribute__((packed)) boot_info_t;

typedef struct {
    uint64_t base_address;
    uint64_t length;
    uint32_t type;
    uint32_t ACPI_ext_att;
}__attribute__((packed)) mem_info_entry_t;

#endif