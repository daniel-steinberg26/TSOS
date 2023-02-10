#ifndef VMM_H
#define VMM_H

#include "utils.h"
#include "pde.h"
#include "pte.h"
#include "pmm.h"


#define ENTRIES 1024

#define PAGE_DIRECTORY_INDEX(x) ((x) >> 22)
#define PAGE_TABLE_INDEX(x) (((x) >> 12) & 0x3ff)
#define PAGE_PHISICAL_ADDRESS(x) (*x & ~0xfff)		// pte's 12-31 bits

#define PAGE_SIZE 4096				// 4KB

typedef uint32_t virtual_addr;

struct ptable {
	pt_entry entries[ENTRIES];
} typedef ptable;

struct pdirectory {
	pd_entry entries[ENTRIES];
} typedef pdirectory;


void vmmngr_allocat_page(pt_entry* pte);
void vmmngr_free_page(pt_entry* pte);

#endif
