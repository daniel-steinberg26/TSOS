#include "vmm.h"

pdirectory* _cur_directory = (pdirectory*)PD_ADDRESS;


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

// Gets the virtual address of a page table from a given virtual address
virtual_addr get_page_table_address(virtual_addr addr) {
	return (virtual_addr)(PD_OFFSET + (PAGE_DIRECTORY_INDEX(addr) << 12));
}

// Switches to a new page directory
bool vmmngr_switch_pdirectory(pdirectory* pd) {

	if (!pd)
		return false;

	_cur_directory = pd;
	asm volatile("mov %0, %%cr3" :: "r"((uint32_t)pd));
	return true;
}

// Gets the address of a free contigious virtual address space according to a wanted size
virtual_addr get_free_address(size_t pages, bool kernel_use) {

	virtual_addr ret_addr = (virtual_addr)(kernel_use ? ((uint32_t)&_kernel_end & ~0xFFF) : PAGE_SIZE);
	size_t pages_counter = 0;

	// This loop runs on every page
	for (virtual_addr addr = ret_addr; addr < (virtual_addr)PD_OFFSET; addr += PAGE_SIZE) {

		// if there is no page table the virtual address is free
		if (!pde_is_present(*get_pde(_cur_directory, addr))) {
			if (pages_counter == 0)
				ret_addr = addr;
			pages_counter += ENTRIES;
			addr += (ENTRIES - 1) * PAGE_SIZE;
		}

		if (pages_counter >= pages)
			return ret_addr;

		if (!pte_is_present(*get_pte((ptable*)get_page_table_address(addr), addr))) {
			pages_counter++;
			if (pages_counter == 1)
				ret_addr = addr;		// set starting address
		}
		else
			pages_counter = 0;
	}
	return NULL;
}

// Maps a page - a physical address to a virtual address. Returns the virtual address or NULL if failed
virtual_addr vmmngr_map_page(virtual_addr vaddr, size_t pages, uint16_t flags) {

	if (!vaddr) {
		vaddr = get_free_address(pages, !(flags & I86_PTE_USER_MODE));
	}

	pd_entry* pd_entry = get_pde(_cur_directory, vaddr);
	virtual_addr virt_pt = get_page_table_address(vaddr);
	virtual_addr save_vaddr = vaddr;
	void* paddr = NULL;
	pt_entry* page = NULL;

	// if the pde does not exist we must create it
	if (!pde_is_present(*pd_entry)) {

		ptable* pt = (ptable*)pmmngr_alloc_block();		// alloc block for a new page table

		if (!pt)
			return NULL;

		// set the pde
		pde_add_attrib(pd_entry, I86_PDE_PRESENT);
		pde_set_frame(pd_entry, (uint32_t)pt);

		memset((void*)virt_pt, I86_PTE_WRITABLE, sizeof(ptable));		// clear table
		vmmngr_flush_tlb(virt_pt);
	}

	for (uint32_t i = 0; i < pages; i++, vaddr += PAGE_SIZE) {

		page = get_pte((ptable*)virt_pt, vaddr);

		// if page is already mapped - fail
		if (pte_is_present(*page))
			return NULL;

		paddr = pmmngr_alloc_block();

		if (!paddr)
			return NULL;

		// set the pte
		pte_add_attrib(page, I86_PTE_PRESENT | flags);
		pte_set_frame(page, (uint32_t)paddr);

		vmmngr_flush_tlb((virtual_addr)page);
	}
	return save_vaddr;
}

// Unmaps a page. Returns if succeeded
bool vmmngr_unmap_page(virtual_addr vaddr, size_t pages) {

	pd_entry* pd_entry = get_pde(_cur_directory, vaddr);
	virtual_addr virt_pt = get_page_table_address(vaddr);
	pt_entry* page = NULL;

	// if the pde doesn't exist - page doesn't exist
	if (!pde_is_present(*pd_entry))
		return false;

	for (uint32_t i = 0; i < pages; i++, vaddr += PAGE_SIZE) {

		page = get_pte((ptable*)virt_pt, vaddr);
		pmmngr_free_block((void*)pte_get_addr(*page));	// free physical memory
		pte_del_attrib(page, I86_PTE_PRESENT);			// unset present flag
		vmmngr_flush_tlb((virtual_addr)page);
	}
	return true;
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