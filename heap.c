#include "heap.h"

static uint32_t* _heap_start = 0;	// address of the first block allocated for the heap
static uint32_t* _heap_end = 0;		// address of the last block allocated for the heap


// Marks a block as allocated by turn on its bit in the block's bit map
static void map_set(uint32_t* bitmap, uint16_t bit) {
	bitmap[bit / FOUR_BYTES] |= (1 << (bit % FOUR_BYTES));
}

// Marks a block as free by turn off its bit in the block's bit map
static void map_unset(uint32_t* bitmap, uint16_t bit) { // d
	bitmap[bit / FOUR_BYTES] &= (0xffffffff ^ (1 << (bit % FOUR_BYTES)));
}

// Checks and returns if a block is allocated by checking if its bit in the block's bit map
static bool map_test(uint32_t* bitmap, uint16_t bit) {
	return bitmap[bit / FOUR_BYTES] & (1 << (bit % FOUR_BYTES));
}

// Returns the id of a block
static uint8_t get_id(uint32_t* bitmap, uint16_t index) {
	return map_test(bitmap, index + 1) << 1 | map_test(bitmap, index);
}

// Returns the first free requested blocks
static int16_t get_free_blocks(uint32_t* bitmap, size_t size) {

	int16_t first_bit = 0;
	size_t size_counter = 0;

	if (size == 0)
		return -1;

	// This loop runs on every bit on the bit map and finds the first free requested blocks
	for (int16_t i = 0; i < BITMAP_END; i += 2) {

		if (size_counter == size)
			return first_bit;

		if (!get_id(bitmap, i)) {
			size_counter++;
			if (size_counter == 1)
				first_bit = i;
		}
		else
			size_counter = 0;
	}
	if (size_counter == size)
		return first_bit;

	return -1;
}

// Initializes the heap
void heap_initialize() {

	_heap_start = (uint32_t*)(KERNEL_VIRT_ADDR + (uint32_t)&_kernel_end - KERNEL_PHYS_ADDR + BLOCK_SIZE * (INITIAL_TABLES - 1));

	if ((uint32_t)&_kernel_end % BLOCK_SIZE != 0)
		_heap_start = (uint32_t*)(((uint32_t)_heap_start + BLOCK_SIZE) & ~0xFFF);

	_heap_end = _heap_start - BLOCK_SIZE / sizeof(uint32_t);
	heap_add_block();
}

// Adds a block to the heap when needed
void heap_add_block() {

	// Allocate physical block and connect it to the end of the virtaul heap address
	_heap_end += BLOCK_SIZE / sizeof(uint32_t);
	vmmngr_map_page(pmmngr_alloc_block(), _heap_end);

	memset(_heap_end, 0, BITMAP_END / BYTE);

	// mark the bitmap at the beginning as allocated memory in the bitmap
	*_heap_end = 0xFF;
}

// Allocates dynamic memory
void* kmalloc(size_t size) {

	uint32_t* heap_block = NULL;
	int16_t index = -1;
	uint8_t blocks_num = size / HEAP_BLOCK_SIZE;
	uint8_t id_options[] = { 0, 1, 2, 3 };
	uint8_t previous_id = 0;
	uint8_t following_id = 0;
	uint8_t* id = 0;

	if (size % HEAP_BLOCK_SIZE != 0)
		blocks_num++;

	for (heap_block = _heap_start; index == -1 && heap_block <= _heap_end; heap_block += BLOCK_SIZE / sizeof(uint32_t)) {
		index = get_free_blocks(heap_block, blocks_num);
	}
	heap_block -= BLOCK_SIZE / sizeof(uint32_t);

	// in case there isn't enough memory
	if (index == -1) {
		heap_add_block();
		index = get_free_blocks(_heap_end, blocks_num);
		heap_block = _heap_end;
	}

	// generate an id that's different from the prevoius and following blocks (1 / 2 / 3 )
	previous_id = get_id(heap_block, index - ID_SIZE);
	following_id = get_id(heap_block, index + blocks_num * ID_SIZE);

	// disable the use of the same id as the prevoius and following blocks
	id_options[previous_id] = 0;
	id_options[following_id] = 0;

	// get the available id
	id = id_options;

	while (*id == 0)
		id++;

	// mark as allocated
	for (uint16_t i = 0; i < blocks_num * ID_SIZE; i += ID_SIZE) {
		if (*id % ID_SIZE == 1)
			map_set(heap_block, index + i);
		if (*id > 1)
			map_set(heap_block, index + i + 1);
	}

	return (void*)(heap_block + HEAP_BLOCK_SIZE * index / ID_SIZE / sizeof(uint32_t));
}

// Allocates memory for an array of num objects of size and zeroes the memory
void* kcalloc(size_t num, size_t size) {

	void* ptr = kmalloc(num * size);
	memset(ptr, 0, size);
	return ptr;
}

// Resizes allocated dynamic memory
void* krealloc(void* ptr, size_t size) {

	uint32_t* heap_block = (uint32_t*)PTR_TO_BITMAP_ADDR(ptr);
	uint16_t index = PTR_TO_BITMAP_INDEX(ptr);
	uint16_t blocks_size = 0;
	uint8_t id = get_id(heap_block, index);
	uint8_t id_check = id;
	uint8_t i = 0;

	for (i = 0; id_check == id; i += ID_SIZE) {
		id_check = get_id(heap_block, index + i);
	}

	blocks_size = (i - ID_SIZE) / ID_SIZE * HEAP_BLOCK_SIZE;

	// check if there is already enough allocated memory
	if (blocks_size - HEAP_BLOCK_SIZE < (uint16_t)size && (uint16_t)size <= blocks_size)
		return ptr;

	void* new_ptr = kmalloc(size);

	memcpy(new_ptr, ptr, size);

	free(ptr);

	return new_ptr;
}

// Releases allocated dynamic memory
void free(void* ptr) {

	uint32_t* heap_block = (uint32_t*)PTR_TO_BITMAP_ADDR(ptr);
	uint16_t index = PTR_TO_BITMAP_INDEX(ptr);
	uint8_t id = get_id(heap_block, index);

	// mark as not allocated
	for (; get_id(heap_block, index) == id; index += ID_SIZE) {
		map_unset(heap_block, index);
		map_unset(heap_block, index + 1);
	}
}