#ifndef HEAP_H
#define HEAP_H

#include "vmm.h"


#define HEAP_ADDR 0xE0000000

#define HEAP_BLOCK_SIZE 16
#define ID_SIZE 2
#define BYTE 8
#define BITMAP_END 512

#define PTR_TO_BITMAP_ADDR(ptr) ((uint32_t)ptr & ~0xFFF)
#define PTR_TO_BITMAP_INDEX(ptr) ((((uint32_t)ptr >> 4) & 0xFF) * ID_SIZE)


// Initializes the heap
void heap_initialize();

// Add block to heap
void heap_add_block();

// Allocates dynamic memory
void* kmalloc(size_t size);

// Allocates memory for an array of num objects of size and zeroes the memory
void* kcalloc(size_t num, size_t size);

// Resizes allocated dynamic memory
void* krealloc(void* ptr, size_t size);

// Releases allocated dynamic memory
void free(void* ptr);

#endif