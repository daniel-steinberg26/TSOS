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

typedef uint32_t virtual_addr;

struct ptable {
	pt_entry entries[ENTRIES];
} typedef ptable;

struct pdirectory {
	pd_entry entries[ENTRIES];
} typedef pdirectory;

// Gets a pointer to the pte of the virtual address parameter
pt_entry* get_pte(ptable* pt, virtual_addr addr);

// Gets a pointer to the pde of the virtual address parameter
pd_entry* get_pde(pdirectory* pd, virtual_addr addr);

// Switches to a new page directory
bool vmmngr_switch_pdirectory(pdirectory* pd);

// Maps a page - a physical address to a virtual address
void vmmngr_map_page(void* paddr, void* vaddr);

// Allocate page and return true if the the page allocated successfully 
bool vmmngr_allocate_page(pt_entry* pte);

// Free page
void vmmngr_free_page(pt_entry* pte);

// flush tlb
void vmmngr_flush_tlb(virtual_addr addr);

// initialize the vmm manager
void vmmngr_initialize();

#endif
