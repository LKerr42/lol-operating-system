#include <mm/paging.h>

static uint64_t* __walk_paging(
    uint64_t virtual_address
) {
    uint64_t cr3 = read_cr3();

    uint64_t pml4_index = PML4_INDEX(virtual_address);
    uint64_t pdpt_index = PDPT_INDEX(virtual_address);
    uint64_t pd_index   = PD_INDEX(virtual_address);
    uint64_t pt_index   = PT_INDEX(virtual_address);

    
}

int paging_get_physical_address(
    uint64_t virtual_address,
    uint64_t* physical_address
) {
    
}