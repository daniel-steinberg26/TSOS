#include "idt.h"

// IDT
static idt_descriptor _idt[MAX_INTERRUPTS];

// IDTR
static idtr           _idtr;