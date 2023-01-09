#include "gdt.h"

// GDT
static gdt_descriptor _gdt[MAX_DESCRIPTORS];

// GDTR
static gdtr           _gdtr;
