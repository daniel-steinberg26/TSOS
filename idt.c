#include "idt.h"

// IDT
static idt_descriptor _idt[MAX_INTERRUPTS];

// IDTR
static idtr           _idtr;


// Installs idtr
static void idt_install()
{
    _asm lidt[_idtr];
}

// Default handler to catch unhandled system interrupts
static void _cdecl i86_default_handler()
{
    // print error - not implemented yet

    for (;;);
}
