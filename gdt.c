#include "gdt.h"

// GDT
static gdt_descriptor _gdt[MAX_DESCRIPTORS];

// GDTR
static gdtr           _gdtr;


// Installs gdtr
static void gdt_install()
{
    void* addr = (void*)&_gdtr;
    __asm__("lgdt (%0)\n" :: "r" (addr));
}


// Setup a descriptor in the gdt 
void gdt_set_descriptor(uint32_t i, uint64_t base, uint64_t limit, uint8_t access, uint8_t grand)
{
    if (i > MAX_DESCRIPTORS)
    {
        return;
    }

    // Reset descriptor to NULL
    memset((void*)&_gdt[i], 0, sizeof(gdt_descriptor));

    // Set limit and base address
    _gdt[i].base_low = (uint16_t)(base & 0xffff);        // only 2 low bytes
    _gdt[i].base_mid = (uint8_t)((base >> 16) & 0xff);   // only the third byte
    _gdt[i].base_high = (uint8_t)((base >> 24) & 0xff);  // only fourth byte
    _gdt[i].limit = (uint16_t)(limit & 0xffff);          // only bits 0-15 (2 low bytes)

    // Set flags
    _gdt[i].flags = access;
    _gdt[i].grand = (uint8_t)((limit >> 16) & 0x0f);     // bits 48-51 of gdt are bits 16-19 of the segegment's limit
    _gdt[i].grand = _gdt[i].grand | (grand & 0xf0);      // only bits 4-7 of grand for the descriptor's grand
}

// Returns descritor
gdt_descriptor* i86_gdt_get_descriptor(int i)
{
    if (i >= MAX_DESCRIPTORS)
    {
        return NULL;
    }
    return &_gdt[i];
}

//Initializes gdt
int i86_gdt_initialize()
{
    // Set gdtr
    _gdtr.address = (uint32_t)&_gdt[0];
    _gdtr.size = sizeof(gdt_descriptor) * MAX_DESCRIPTORS - 1;

    // Set null descriptor
    gdt_set_descriptor(0, 0, 0, 0, 0);

    // Set kernel's code descriptor
    gdt_set_descriptor(1, 0, 0xffffffff,
        I86_GDT_DESC_READABLE_WRITEABLE | I86_GDT_DESC_EXECUTABLE | I86_GDT_DESC_CODE_DATA | I86_GDT_DESC_IN_MEMORY,
        I86_GDT_GRAND_LIMIT_HIGH_MASK | I86_GDT_DESC_32_BIT | I86_GDT_DESC_GRANULARITY_4K);

    // Set kernel's data descriptor
    gdt_set_descriptor(2, 0, 0xffffffff,
        I86_GDT_DESC_READABLE_WRITEABLE | I86_GDT_DESC_CODE_DATA | I86_GDT_DESC_IN_MEMORY,
        I86_GDT_GRAND_LIMIT_HIGH_MASK | I86_GDT_DESC_32_BIT | I86_GDT_DESC_GRANULARITY_4K);

    // Set user's data descriptor
    gdt_set_descriptor(3, 0, 0xffffffff,
        I86_GDT_DESC_READABLE_WRITEABLE | I86_GDT_DESC_EXECUTABLE | I86_GDT_DESC_IN_MEMORY | I86_GDT_DESC_PRIVILEGE_LEVEL_3,
        I86_GDT_GRAND_LIMIT_HIGH_MASK | I86_GDT_DESC_32_BIT | I86_GDT_DESC_GRANULARITY_4K);

    // Set user's data descriptor
    gdt_set_descriptor(4, 0, 0xffffffff,
        I86_GDT_DESC_READABLE_WRITEABLE | I86_GDT_DESC_CODE_DATA | I86_GDT_DESC_IN_MEMORY | I86_GDT_DESC_PRIVILEGE_LEVEL_3,
        I86_GDT_GRAND_LIMIT_HIGH_MASK | I86_GDT_DESC_32_BIT | I86_GDT_DESC_GRANULARITY_4K);

    gdt_install();

    return 0;
}