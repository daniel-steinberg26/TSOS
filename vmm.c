#include "vmm.h"

pdirectory* _cur_directory = NULL;


// Gets a pointer to the pte of the virtual address parameter
pt_entry* get_pte(ptable* pt, virtual_addr addr) {

	if (pt)
		return &pt->entries[PAGE_TABLE_INDEX(addr)];

	return NULL;
}

// Gets a pointer to the pde of the virtual address parameter
pd_entry* get_pde(pdirectory* pd, virtual_addr addr) {

	if (pd)
		return &pd->entries[PAGE_DIRECTORY_INDEX(addr)];

	return NULL;
}

// Switches to a new page directory
bool vmmngr_switch_pdirectory(pdirectory* pd) {

	if (!pd)
		return false;

	_cur_directory = pd;
	asm volatile("mov %0, %%cr3" :: "r"((uint32_t)pd));
	return true;
}

// Maps a page
void vmmngr_map_page(void* paddr, void* vaddr) {

	uint32_t pd_index = PAGE_DIRECTORY_INDEX((uint32_t)vaddr);
	pd_entry* dir = &_cur_directory->entries[pd_index];

	// if the pde does not exist we must create it
	if (!pde_is_present(*dir)) {

		ptable* pt = (ptable*)pmmngr_alloc_block();		// alloc block for a new page table

		if (!pt)
			return;

		memset(pt, 0, sizeof(ptable));					// clear it

		// add the table to the current directory
		pd_entry* pd = &_cur_directory->entries[pd_index];
		pde_add_attrib(pd, I86_PDE_PRESENT);
		pde_add_attrib(pd, I86_PDE_WRITABLE);
		pde_set_frame(pd, (uint32_t)pt);
	}
	ptable* pt = (ptable*)pde_get_addr(*dir);			// get the table

	// add the page to the table
	uint32_t pt_index = PAGE_TABLE_INDEX((uint32_t)vaddr);
	pt_entry* page = &pt->entries[pt_index];
	pte_add_attrib(page, I86_PTE_PRESENT);
	pte_set_frame(page, (uint32_t)paddr);
}

// Allocates a page and returns if succeeded
bool vmmngr_allocate_page(pt_entry* pte) {

	// allocate a block on physical memory and connect it to the new page table
	void* phy_addr = pmmngr_alloc_block();

	if (!phy_addr)
		return false;

	pte_add_attrib(pte, I86_PTE_PRESENT);
	pte_set_frame(pte, (uint32_t)phy_addr);
	return true;
}

// Releases a page
void vmmngr_free_page(pt_entry* pte) {

	// get the physical memory of the page and free the block 
	void* phy_addr = (void*)pte_get_addr(*pte);
	if (phy_addr)
		pmmngr_free_block(phy_addr);
	pte_del_attrib(pte, I86_PTE_PRESENT);
}

// Flushes the tlb
void vmmngr_flush_tlb(virtual_addr addr) {
	__asm__ __volatile__("cli\n" "invlpg (%0)\n" "sti" :: "r"((uint32_t)addr) : "memory");
}

// Initializes the vmm
void vmmngr_initialize() {

	/* at this moment, the current existing paging structurs are as follows:
	   - the main and only page directory at 0xFFFFF000 virtual
	   - the identity map table at the directory first entry (0)
	   - and the kernel table at index 300h in the directory
	*/

	// free the identity mapping
	_cur_directory->entries[0] = I86_PDE_WRITABLE;
}