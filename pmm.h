#ifndef PMM_H
#define PMM_H

#include "utils.h"


// Marks a block as allocated by turn on its bit in the pmm bit blocks map 
void map_set(uint32_t bit);

// Marks a block as free by turn off its bit in the pmm bit blocks map 
void map_unset(uint32_t bit);

// Checks and returns if a block is allocated by checking if its bit in the pmm bit blocks map is 1
bool map_test(uint32_t bit);

// 
uint32_t map_first_free();

// 
uint32_t map_first_free_sequence(size_t size)

// Allocates a block of memory
void* alloc_block();

// Allocates 'size' blocks of memory
void* alloc_blocks(size_t size);

// Releases a block of memory
void free_block(void* p);

// Releases blocks of memory
void free_blocks(void* p, size_t size);

#endif