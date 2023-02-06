#ifndef PTE_H
#define PTE_H

#include "utils.h"


#define I86_PTE_PRESENT 1
#define I86_PTE_WRITABLE 2
#define I86_PTE_USER_MODE 4
#define I86_PTE_FRAME 0x7FFFF000


typedef uint32_t pt_entry;			//  page table entry - page


// Sets pte bit
void pte_add_attrib(pt_entry* entry, uint32_t attrib);

// Clears pte bit
void pte_del_attrib(pt_entry* entry, uint32_t attrib);

// Sets frame address
void pte_set_frame(pt_entry* entry, uint32_t addr);

// Returns if a page is present in the RAM
bool pte_is_present(pt_entry entry);

// Returns if a page is writable
bool pte_is_writable(pt_entry entry);

// Returns a page's frame address
uint32_t pte_get_addr(pt_entry entry);

#endif