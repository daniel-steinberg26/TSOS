#ifndef PMM_H
#define PMM_H

#include "utils.h"


#define BLOCK_SIZE 4096
#define MAX 32736
#define FOUR_BYTES 32
#define KB 1024

// Marks a block as allocated by turn on its bit in the pmm bit blocks map 
void map_set(uint32_t bit);

// Marks a block as free by turn off its bit in the pmm bit blocks map 
void map_unset(uint32_t bit);

// Checks and returns if a block is allocated by checking if its bit in the pmm bit blocks map is 1
bool map_test(uint32_t bit);
	
// Finds the first free block
uint32_t map_first_free();

// Finds the first free sequence of blocks
uint32_t map_first_free_sequence(size_t size);

// Initialize the pmm
void pmmngr_initialize(size_t memSize, uint32_t* bitmap);

// Initialize a region for use
void pmmngr_init_region(uint32_t base, size_t size);

// deinitialize a region (memory for kernel use only)
void pmmngr_deinit_region(uint32_t base, size_t size);

// Allocates a block of memory
void* alloc_block();

// Allocates 'size' blocks of memory
void* alloc_blocks(size_t size);

// Releases a block of memory
void free_block(void* p);

// Releases blocks of memory
void free_blocks(void* p, size_t size);

#endif