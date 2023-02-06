#ifndef PDE_H
#define PDE_H

#include "utils.h"


#define I86_PDE_PRESENT 1
#define I86_PDE_WRITABLE 2
#define I86_PDE_USER_MODE 4
#define I86_PDE_4MB_PAGES 128
#define I86_PDE_FRAME 0x7FFFF000


typedef uint32_t pd_entry;			//  page directory entry


// Sets pde bit
void pde_add_attrib(pd_entry* entry, uint32_t attrib);

// Clears pde bit
void pde_del_attrib(pd_entry* entry, uint32_t attrib);

// Sets frame address
void pde_set_frame(pd_entry* entry, uint32_t addr);

// Returns if a page table is present in the RAM
bool pde_is_present(pd_entry entry);

// Returns if a page table is writable
bool pde_is_writable(pd_entry entry);

// Returns if a page table is in user mode
bool pde_is_user(pd_entry entry);

// Returns if a page table contains 4mb sized pages
bool pde_is_4mb(pd_entry entry);

// Enables global pages
void pde_enable_global(pd_entry entry);

// Returns a page's frame address
uint32_t pde_get_addr(pd_entry entry);

#endif