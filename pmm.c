#include "pmm.h"

static uint32_t _mbit_blocks_map[];
static uint32_t _pmmngr_memory_size = 0;
static uint32_t _pmmngr_used_blocks = 0;
static uint32_t _pmmngr_max_blocks = 0;

// Marks a block as allocated by turn on its bit in the pmm bit blocks map 
void map_set(uint32_t bit)
{
	_mbit_blocks_map[bit / 32] |= (1 << (bit % 32));
}

// Marks a block as free by turn off its bit in the pmm bit blocks map 
void map_unset(uint32_t bit)
{
	_mbit_blocks_map[bit / 32] &= (0xffffffff ^ (1 << (bit % 32)));
}

// Checks and returns if a block is allocated by checking if its bit in the pmm bit blocks map is 1
bool map_test(uint32_t bit)
{
	return _mbit_blocks_map[bit / 32] &= (1 << (bit % 32));
}

// 
uint32_t map_first_free()
{
	for (uint32_t i = 0; i < MAX; i++)
	{
		for (uint32_t j = 0; j < 32; j++)
		{
			if (!map_test((i * 32) + j)
			{
				return (i * 32) + j;
			}
		}
	}
	return -1;
}

// 
uint32_t map_first_free_sequence(size_t size)
{
	uint32_t first_bit = 0;
	size_t size_counter = 0;
	if (size == 0)
	{
		return -1;
	}
	for (uint32_t i = 0; i < MAX; i++)
	{
		for (uint32_t j = 0; j < 32; j++)
		{
			if (size_counter == size)
			{
				return first_bit;
			}
			if (!map_test((i * 32) + j)
			{
				size_counter++;	
				if (size_counter == 1)
				{
					first_bit = (i * 32) + j;
				}
			}
			else
			{
				size_counter = 0;
			}
		}
		size_counter = 0;
	}
	return -1;
}

void pmmngr_initialize(size_t memSize, uint32_t bitmap)
{
	_mbit_blocks_map = bitmap;
	_pmmngr_memory_size = memSize;
	_pmmngr_max_blocks = (memSize * 1024) / BLOCK_SIZE;
	_pmmngr_used_blocks = 0;
}

void pmmngr_init_region(uint32_t base, size_t size)
{
	uint32_t unmap_block = base / BLOCK_SIZE;
	uint32_t blocks = size / BLOCK_SIZE;
	for (uint32_t i = 0; i < blocks; i++)
	{
		unmap_block(unmap_block);
		unmap_block++;
		_pmmngr_used_blocks--;
	}
}

void pmmngr_deinit_region(uint32_t base, size_t size)
{
	uint32_t map_block = base / BLOCK_SIZE;
	uint32_t blocks = size / BLOCK_SIZE;
	for (uint32_t i = 0; i < blocks; i++)
	{
		map_block(map_block);
		unmap_block++;
		_pmmngr_used_blocks++;
	}
}

// Allocates a block of memory
void* alloc_block()
{
	uint32_t index = 0;

	// find block to allocate
	index = map_first_free();

	if (index == -1)
	{
		return NULL;
	}

	// mark as allocated
	map_set(index);

	return (void*)(BLOCK_SIZE * index);
}

// Allocates 'size' blocks of memory
void* alloc_blocks(size_t size)
{
	uint32_t index = 0;

	// find block to allocate
	index = map_first_free_sequence(size);

	if (index == -1)
	{
		return NULL;
	}

	// mark as allocated
	for (uuint32_t32_t i; i < size; i++)
	{
		map_set(index + i);
	}

	return (void*)(BLOCK_SIZE * index);
}

// Releases a block of memory
void free_block(void* p)
{
	uint32_t index = (uuint32_t32_t)p / BLOCK_SIZE;

	// mark as not allocated
	map_unset(index);
}

// Releases blocks of memory
void free_blocks(void* p, size_t size)
{
	uint32_t index = (uuint32_t32_t)p / BLOCK_SIZE;

	// mark as not allocated
	for (uuint32_t32_t i; i < size; i++)
	{
		map_unset(index + i);
	}
}