#ifndef VMM_H
#define VMM_H

#include "pde.h"
#include "pte.h"
#include "pmm.h"
#include "screenDriver.h"


#define ENTRIES 1024

#define PAGE_DIRECTORY_INDEX(x) ((uint32_t)x >> 22)
#define PAGE_TABLE_INDEX(x) (((uint32_t)x >> 12) & 0x3ff)
#define PAGE_PHISICAL_ADDRESS(x) (*x & ~0xfff)		// pte's 12-31 bits

#define PAGE_SIZE 4096				// 4KB

#define PD_ADDRESS 0xFFFFF000
#define PD_OFFSET 0xFFC00000

#define KERNEL_VIRT_ADDR 0xC0000000

#define INITIAL_TABLES 3


typedef void* virtual_addr;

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

// Gets the address of a free contigious virtual address space according to a wanted size
virtual_addr get_free_address(size_t pages, bool kernel_use);

// Maps a page - a physical address to a virtual address. Returns the virtual address or NULL if failed
virtual_addr vmmngr_map_page(virtual_addr vaddr, size_t pages, uint16_t flags);

// Unmaps a page. Returns if succeeded
bool vmmngr_unmap_page(virtual_addr vaddr, size_t pages);

// Flushes the tlb
void vmmngr_flush_tlb(virtual_addr addr);

// Initializes the vmm
void vmmngr_initialize();

#endif
