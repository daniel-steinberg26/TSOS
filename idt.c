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

// Returns an iterrupt desriptor
extern idt_descriptor* i86_get_ir(uint32_t i)
{
    if (i > MAX_INTERRUPTS)
    {
        return NULL;
    }
    return &_idt[i];
}

//installs interrupt handler into IDT
int i86_install_ir(uint32_t i, uint16_t flags, uint16_t selector, I86_IRQ_HANDLER irq)
{
    if (i > MAX_INTERRUPTS)
    {
        return 0;
    }

    if (!irq)
    {
        return 0;
    }

    // Get base address of interrupt handler
    uint32_t base = (uint32_t) & (*irq);                      // supposed to be 64 but our system is 32 bits

    // Set limit and base address
    _idt[i].base_low = uint16_t(base & 0xffff);             // only 2 low bytes
    _idt[i].base_high = uint16_t((base >> 16) & 0xffff);    // only the third byte
    _idt[i].selector = selector;
    _idt[i].reserved = 0;
    _idt[i].flags = uint8_t(flags);                         // only high byte

    return 0;
}

// Initializes idt
int i86_idt_initialize(uint16_t code_selector)
{
    // Set idtr
    _idtr.address = (uint32_t)&_idt[0];
    _idtr.size = sizeof(idt_descriptor) * MAX_INTERRUPTS - 1;

    // Null out the idt
    memset((void*)&_idt[0], NULL, sizeof(idt_descriptor) * MAX_INTERRUPTS - 1);

    for (int i = 0; i < MAX_INTERRUPTS; i++)
    {
        i86_install_ir(i, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT,
            code_selector, (I86_IRQ_HANDLER)i86_default_handler)
    }

    idt_install();

    return 0;
}