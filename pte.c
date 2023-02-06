#include "pte.h"

// Sets pte bit
void pte_add_attrib(pt_entry* entry, uint32_t attrib) {
	*entry |= attrib;
}

// Clears pte bit
void pte_del_attrib(pt_entry* entry, uint32_t attrib) {
	*entry ^= attrib;
}

// Sets frame address
void pte_set_frame(pt_entry* entry, uint32_t addr) {
	*entry = (*entry & ~I86_PTE_FRAME) | addr;
}

// Returns if a page is present in the RAM
bool pte_is_present(pt_entry entry) {
	return entry & I86_PTE_PRESENT;
}

// Returns if a page is writable
bool pte_is_writable(pt_entry entry) {
	return entry & I86_PTE_WRITABLE;
}

// Returns a page's frame address
uint32_t pte_get_addr(pt_entry entry) {
	return entry & I86_PTE_FRAME;
}