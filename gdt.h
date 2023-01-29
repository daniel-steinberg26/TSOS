#ifndef GDT_H
#define GDT_H

#include "utils.h"

#define MAX_DESCRIPTORS                 6

#define I86_GDT_DESC_ACCESS             1           // used with virtual memory
#define I86_GDT_DESC_READABLE_WRITEABLE 2           // default is readable
#define I86_GDT_DESC_EXPANSION          4
#define I86_GDT_DESC_EXECUTABLE         8           // for code segement
#define I86_GDT_DESC_CODE_DATA          16          // default is system, else data/code
#define I86_GDT_DESC_PRIVILEGE_LEVEL_1  32  
#define I86_GDT_DESC_PRIVILEGE_LEVEL_2  64  
#define I86_GDT_DESC_PRIVILEGE_LEVEL_3  96  
#define I86_GDT_DESC_IN_MEMORY          128         // used with virtual memory

#define I86_GDT_GRAND_LIMIT_HIGH_MASK	0x0f
#define I86_GDT_DESC_GRAND_OS           16
#define I86_GDT_DESC_32_BIT             64
#define I86_GDT_DESC_GRANULARITY_4K     128


typedef struct gdt_descriptor {

    // Bits 0-15 of the segment limit
    uint16_t limit;

    // Bits 0-23 of the base address
    uint16_t base_low;
    uint8_t base_mid;

    // Descriptor's flags
    uint8_t flags;

    // Descriptor's grandularity
    uint8_t grand;

    // Bits 24-32 of the base address
    uint8_t base_high;
} __attribute__((packed)) gdt_descriptor;


typedef struct gdtr {

    // Size of the entire gdt
    uint16_t size;

    // Base address of the gdt
    uint32_t address;
} __attribute__((packed)) gdtr;


// Setup a descriptor in the gdt 
void gdt_set_descriptor(uint32_t i, uint64_t base, uint64_t limit, uint8_t access, uint8_t grand);

// Returns descritor
gdt_descriptor* i86_gdt_get_descriptor(int i);

// Initializes gdt
int i86_gdt_initialize();

#endif