#include "pmm.h"

static uint32_t _pmmngr_blocks_map[MAX];			// bit map
static uint32_t _pmmngr_used_blocks = 0;

// Marks a block as allocated by turn on its bit in the pmm bit blocks map 
static void map_set(uint32_t bit) {
	_pmmngr_blocks_map[bit / FOUR_BYTES] |= (1 << (bit % FOUR_BYTES));
}

// Marks a block as free by turn off its bit in the pmm bit blocks map 
static void map_unset(uint32_t bit) {
	_pmmngr_blocks_map[bit / FOUR_BYTES] &= (0xffffffff ^ (1 << (bit % FOUR_BYTES)));
}

// Checks and returns if a block is allocated by checking if its bit in the pmm bit blocks map is 1
static bool map_test(uint32_t bit) {
	return _pmmngr_blocks_map[bit / FOUR_BYTES] & (1 << (bit % FOUR_BYTES));
}

// Returns the first free block in the memory
static int32_t map_first_free() {

	// This loop runs on every bit on the bit map and finds the first free block
	for (uint32_t i = 0; i < MAX; i++) {

		for (uint32_t j = 0; j < FOUR_BYTES; j++) {

			if (!map_test(i * FOUR_BYTES + j))
				return (i * FOUR_BYTES) + j;
		}
	}
	return -1;
}

// Returns the first sequence of free blocks
static int32_t map_first_free_sequence(size_t size) {

	uint32_t first_bit = 0;
	size_t size_counter = 0;

	if (size == 0)
		return -1;

	// This loop runs on every bit on the bit map and finds the first free sequence of blocks
	for (uint32_t i = 0; i < MAX; i++) {

		for (uint32_t j = 0; j < FOUR_BYTES; j++) {

			if (size_counter == size)
				return first_bit;

			if (!map_test(i * FOUR_BYTES + j)) {
				size_counter++;
				if (size_counter == 1)
					first_bit = (i * FOUR_BYTES) + j;
			}
			else
				size_counter = 0;
		}
	}
	return -1;
}

// Initilaizes the pmm
void pmmngr_initialize() {

	uint32_t first = KERNEL_PHYS_ADDR / BLOCK_SIZE;
	uint32_t end = first + ((uint32_t)&_kernel_end - (uint32_t)&_kernel_start) / BLOCK_SIZE;

	if (((uint32_t)&_kernel_end - (uint32_t)&_kernel_start) % BLOCK_SIZE)
		end++;

	// Mark kernel's memory blocks as used
	for (uint32_t i = first; i <= end; i++) {
		map_set(i);
	}
	
	map_set(VGA / BLOCK_SIZE);			// mark the VGA as used
	map_set(STACK / BLOCK_SIZE);		// mark the stack as used
	map_set(0);							// mark 0x0 address
	map_set(KERNEL_TABLE / BLOCK_SIZE);	// mark kernel table
	map_set(PD_PHYS_ADDR / BLOCK_SIZE);	// mark page directory

	_pmmngr_used_blocks = end - first + 1;
}

// Initializes blocks for use
void pmmngr_init_region(uint32_t base, size_t size) {

	uint32_t unmap_block = base / BLOCK_SIZE;
	uint32_t blocks = size / BLOCK_SIZE;

	for (uint32_t i = 0; i < blocks; i++) {

		map_unset(unmap_block);
		unmap_block++;
		_pmmngr_used_blocks--;
	}
}

// deinitializes blocks for kernel use so the pmm can't access this memory
void pmmngr_deinit_region(uint32_t base, size_t size) {

	uint32_t map_block = base / BLOCK_SIZE;
	uint32_t blocks = size / BLOCK_SIZE;

	for (uint32_t i = 0; i < blocks; i++) {

		map_set(map_block);
		map_block++;
		_pmmngr_used_blocks++;
	}	
}

// Allocates a block of memory
void* pmmngr_alloc_block() {

	int32_t index = 0;

	// find block to allocate
	index = map_first_free();

	if (index == -1)
		return NULL;

	// mark as allocated
	map_set(index);

	_pmmngr_used_blocks++;

	return (void*)(BLOCK_SIZE * index);
}

// Allocates 'size' blocks of memory
void* pmmngr_alloc_blocks(size_t size) {

	int32_t index = 0;

	// find block to allocate
	index = map_first_free_sequence(size);

	if (index == -1)
		return NULL;

	// mark as allocated
	for (uint32_t i = 0; i < size; i++) {
		map_set(index + i);
	}

	_pmmngr_used_blocks += size;

	return (void*)(BLOCK_SIZE * index);
}

// Releases a block of memory
void pmmngr_free_block(void* p) {

	uint32_t index = (uint32_t)p / BLOCK_SIZE;

	// mark as not allocated
	map_unset(index);

	_pmmngr_used_blocks--;
}

// Releases blocks of memory
void pmmngr_free_blocks(void* p, size_t size) {

	uint32_t index = (uint32_t)p / BLOCK_SIZE;

	// mark as not allocated
	for (uint32_t i = 0; i < size; i++) {
		map_unset(index + i);
	}

	_pmmngr_used_blocks -= size;
}