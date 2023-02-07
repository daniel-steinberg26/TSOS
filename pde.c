#include "pde.h"

// Sets pde bit
void pde_add_attrib(pd_entry* entry, uint32_t attrib) {
	*entry |= attrib;
}

// Clears pde bit
void pde_del_attrib(pd_entry* entry, uint32_t attrib) {
	*entry ^= attrib;
}

// Sets frame address
void pde_set_frame(pd_entry* entry, uint32_t addr) {
	*entry = (*entry & ~I86_PDE_FRAME) | addr;
}

// Returns if a page is present in the RAM
bool pde_is_present(pd_entry entry) {
	return entry & I86_PDE_PRESENT;
}

// Returns if a page is writable
bool pde_is_writable(pd_entry entry) {
	return entry & I86_PDE_WRITABLE;
}

// Returns if a page table is in user mode
bool pde_is_user(pd_entry entry) {
	return entry & I86_PDE_USER_MODE;
}

// Returns if a page table contains 4mb sized pages
bool pde_is_4mb(pd_entry entry) {
	return entry & I86_PDE_4MB_PAGES;
}

// Enables global pages
void pde_enable_global(pd_entry entry) {
}

// Returns a page's frame address
uint32_t pde_get_addr(pd_entry entry) {
	return entry & I86_PDE_FRAME;
}