#ifndef VMM_H
#define VMM_H

#include "utils.h"
#include "pde.h"
#include "pte.h"
#include "pmm.h"
#include "screenDriver.h"


#define ENTRIES 1024

#define PAGE_DIRECTORY_INDEX(x) ((x) >> 22)
#define PAGE_TABLE_INDEX(x) (((x) >> 12) & 0x3ff)
#define PAGE_PHISICAL_ADDRESS(x) (*x & ~0xfff)		// pte's 12-31 bits

#define PAGE_SIZE 4096				// 4KB

#define KERNEL_PHYS_ADDR 0x100000
#define KERNEL_VIRT_ADDR 0xC0000000

#define INITIAL_TABLES 3

typedef uint32_t virtual_addr;

typedef struct ptable {
	pt_entry entries[ENTRIES];
} ptable;

typedef struct pdirectory {
	pd_entry entries[ENTRIES];
} pdirectory;

// Gets a pointer to the pte of the virtual address parameter
pt_entry* get_pte(ptable* pt, virtual_addr addr);

// Gets a pointer to the pde of the virtual address parameter
pd_entry* get_pde(pdirectory* pd, virtual_addr addr);

// Switches to a new page directory
bool vmmngr_switch_pdirectory(pdirectory* pd);

// Maps a page - a physical address to a virtual address
void vmmngr_map_page(void* paddr, void* vaddr);

// Allocates a page and returns if succeeded
bool vmmngr_allocate_page(pt_entry* pte);

// Releases a page
void vmmngr_free_page(pt_entry* pte);

// Flushes the tlb
void vmmngr_flush_tlb(virtual_addr addr);

// Initializes the vmm
void vmmngr_initialize();

#endif
