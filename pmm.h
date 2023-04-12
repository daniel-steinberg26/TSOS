#ifndef PMM_H
#define PMM_H

#include "utils.h"


#define BLOCK_SIZE 4096
#define MAX 32736
#define FOUR_BYTES 32

#define STACK 0x8F000
#define VGA 0xB8000

#define KERNEL_PHYS_ADDR 0x100000

#define KERNEL_TABLE 0x1002000
#define PD_PHYS_ADDR 0x1000000


extern uint32_t _kernel_start;
extern uint32_t _kernel_end;


// Initializes the pmm
void pmmngr_initialize();

// Initializes a region for use
void pmmngr_init_region(uint32_t base, size_t size);

// deinitializes a region (memory for kernel use only)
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