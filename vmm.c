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

	int i = 0;
	unsigned int frame = 0;
	pt_entry* page = NULL;
	virtual_addr virt_addr = 0;
	virtual_addr table_addr = 0;

	ptable* ident_map_table = (ptable*)pmmngr_alloc_block();
	if (!ident_map_table->entries[0])
		return;

	ptable* kernel_table = (ptable*)pmmngr_alloc_block();
	if (!kernel_table)
		return;

	// clear page tables
	memset(ident_map_table, 0, sizeof(ptable));
	memset(kernel_table, 0, sizeof(ptable));

	// first 4mb have to be identity mapped
	for (i = 0, frame = 0; i < ENTRIES; i++, frame += PAGE_SIZE) {
		// create page with every frame address
		pt_entry* page = &ident_map_table->entries[i];
		pte_add_attrib(page, I86_PTE_PRESENT);
		pte_set_frame(page, frame);
	}

	// this is the first virtual address after the kernel
	table_addr = (virtual_addr)(KERNEL_VIRT_ADDR + (uint32_t)&_kernel_end - KERNEL_PHYS_ADDR);

	if (table_addr % PAGE_SIZE != 0)
		table_addr = (table_addr & ~0xFFF) + PAGE_SIZE;

	// map the kernel's physical memory to 3GB virtual
	for (frame = KERNEL_PHYS_ADDR, virt_addr = KERNEL_VIRT_ADDR; virt_addr < table_addr; frame += PAGE_SIZE, virt_addr += PAGE_SIZE) {
		// create page with every frame address
		pt_entry* page = &kernel_table->entries[PAGE_TABLE_INDEX(virt_addr)];
		pte_add_attrib(page, I86_PTE_PRESENT);
		pte_set_frame(page, frame);
	}

	// map the kernel table and the directory to the addresses after the kernel
	for (frame = (uint32_t)kernel_table; frame < INITIAL_TABLES * PAGE_SIZE; frame += PAGE_SIZE, table_addr += PAGE_SIZE) {
		page = &kernel_table->entries[PAGE_TABLE_INDEX(table_addr)];
		pte_add_attrib(page, I86_PTE_PRESENT);
		pte_add_attrib(page, I86_PTE_WRITABLE);
		pte_set_frame(page, frame);
	}

	// create default pdirectory table
	pdirectory* dir = (pdirectory*)pmmngr_alloc_block();
	if (!dir)
		return;
	memset(dir, 0, sizeof(pdirectory));

	// add the kernel entry to the directory table
	pd_entry* kernel_entry = &dir->entries[PAGE_DIRECTORY_INDEX(KERNEL_VIRT_ADDR)];
	pde_set_frame(kernel_entry, (uint32_t)kernel_table);
	pde_add_attrib(kernel_entry, I86_PDE_PRESENT);
	pde_add_attrib(kernel_entry, I86_PDE_WRITABLE);

	// add the identity map page table to the directory table
	pd_entry* first_phys_entry = &dir->entries[PAGE_DIRECTORY_INDEX(0x0)];
	pde_set_frame(first_phys_entry, (uint32_t)ident_map_table);
	pde_add_attrib(first_phys_entry, I86_PDE_PRESENT);
	pde_add_attrib(first_phys_entry, I86_PDE_WRITABLE);

	// switch page directory
	vmmngr_switch_pdirectory(dir);

	// assign the virtual address only to _cur_directory 
	_cur_directory = (pdirectory*)(table_addr - PAGE_SIZE);

	// enable paging
	__asm__ __volatile__("mov %%cr0, %%eax\n" "or $0x80000000, %%eax\n" "mov %%eax, %%cr0" :::);

	// jump to new kernel location
	void* address = (void*)((&& lable) + KERNEL_VIRT_ADDR - KERNEL_PHYS_ADDR);

	goto* address;

lable:
	printf("%x", 0);

	// free first 4mb
	for (i = 0; i < ENTRIES; i++) {
		vmmngr_free_page(&ident_map_table->entries[i]);
	}
	// free the identity map table itself
	pde_del_attrib(&_cur_directory->entries[0], I86_PDE_PRESENT);
	pmmngr_free_block(ident_map_table);
}