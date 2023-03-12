#ifndef HEAP_H
#define HEAP_H

#include "vmm.h"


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