#ifndef IDT_H
#define IDT_H

#include "screenDriver.h"

#define MAX_INTERRUPTS 256

#define I86_IDT_DESC_BIT_16  6
#define I86_IDT_DESC_BIT_32  14
#define I86_IDT_DESC_RING_1  32
#define I86_IDT_DESC_RING_2  64
#define I86_IDT_DESC_RING_3  96
#define I86_IDT_DESC_PRESENT 128


typedef struct idt_descriptor {

    // Interrupt / Trap Gate: Bits 0-15 of the IR
    // Task Gate: not used
    uint16_t base_low;

    // Interrupt / Trap Gate: Segment Selector (Useually 0x10)
    // Task Gate: TSS Selector
    uint16_t selector;

    // Bits 31-35 are not used (11-15)
    // Bits 36-38 must be 0 for trap gates (for task gates they are not used
    uint8_t reserved;

    // IDT's flags
    uint8_t flags;

    // Interrupt / Trap Gate: Bits 16-31 of the IR
    // Task Gate: not used
    uint16_t base_high;
} __attribute__((packed)) idt_descriptor;


typedef struct idtr {

    // Size of the idt
    uint16_t size;

    // Base address of the idt
    uint32_t address;
} __attribute__((packed)) idtr;


// Returns an iterrupt desriptor
idt_descriptor* i86_get_ir(uint32_t i);

// Installs interrupt handler into IDT
int i86_install_ir(uint32_t i, uint8_t flags, uint16_t selector, uint32_t irq);

// Initializes idt
int i86_idt_initialize(uint16_t code_selector);

// This function handles all the exceptions
void exception_handler(int exception);

// Installs 32 essential interrupt srevice routines on the IDT
void install_isr();

// Installs 16 (hardware) interrupt requests on the IDT
void install_irq();

#endif