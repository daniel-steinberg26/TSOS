#ifndef PMM_H
#define PMM_H

#include "utils.h"


#define BLOCK_SIZE 4096
#define MAX 32736
#define FOUR_BYTES 32
#define KB 1024


extern uint32_t _kernel_start;
extern uint32_t _kernel_end;


// Initialize the pmm
void pmmngr_initialize(size_t memSize);

// Initialize a region for use
void pmmngr_init_region(uint32_t base, size_t size);

// deinitialize a region (memory for kernel use only)
void pmmngr_deinit_region(uint32_t base, size_t size);

// Allocates a block of memory
void* pmmngr_alloc_block();

// Allocates 'size' blocks of memory
void* pmmngr_alloc_blocks(size_t size);

// Releases a block of memory
void pmmngr_free_block(void* p);

// Releases blocks of memory
void pmmngr_free_blocks(void* p, size_t size);

#endif