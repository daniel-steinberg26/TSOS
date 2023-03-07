#include "idt.h"

// IDT
static idt_descriptor _idt[MAX_INTERRUPTS];

// IDTR
static idtr           _idtr;

extern void isr0();
extern void isr1();
extern void isr2();
extern void isr3();
extern void isr4();
extern void isr5();
extern void isr6();
extern void isr7();
extern void isr8();
extern void isr9();
extern void isr10();
extern void isr11();
extern void isr12();
extern void isr13();
extern void isr14();
extern void isr15();
extern void isr16();
extern void isr17();
extern void isr18();
extern void isr19();
extern void isr20();
extern void isr21();
extern void isr22();
extern void isr23();
extern void isr24();
extern void isr25();
extern void isr26();
extern void isr27();
extern void isr28();
extern void isr29();
extern void isr30();
extern void isr31();

extern void irq0();
extern void irq1();
extern void irq2();
extern void irq3();
extern void irq4();
extern void irq5();
extern void irq6();
extern void irq7();
extern void irq8();
extern void irq9();
extern void irq10();
extern void irq11();
extern void irq12();
extern void irq13();
extern void irq14();
extern void irq15();

// Installs idtr
static void idt_install() {

    void* addr = (void*)&_idtr;
    __asm__ ("lidt (%0)\n" :: "r" (addr));
}

// Default handler to catch unhandled system interrupts
void i86_default_handler() {

    // print error - not implemented yet

    *((char*)(0xB8080)) = '@';
    *((char*)(0xB8082)) = '@';
    *((char*)(0xB8084)) = '@';


    for (;;) {}
}

// Returns an iterrupt desriptor
idt_descriptor* i86_get_ir(uint32_t i) {

    if (i > MAX_INTERRUPTS)
        return NULL;

    return &_idt[i];
}

//installs interrupt handler into IDT
int i86_install_ir(uint32_t i, uint8_t flags, uint16_t selector, uint32_t irq) {

    if (i > MAX_INTERRUPTS)
        return 0;

    if (!irq)
        return 0;

    // Set limit and base address
    _idt[i].base_low = (uint16_t)(irq & 0xffff);              // only 2 low bytes
    _idt[i].base_high = (uint16_t)((irq >> 16) & 0xffff);     // only the third byte
    _idt[i].selector = selector;
    _idt[i].reserved = 0;
    _idt[i].flags = flags;                                    // only high byte

    return 0;
}

// Initializes idt
int i86_idt_initialize(uint16_t code_selector) {

    // Set idtr
    _idtr.address = (uint32_t)&_idt[0];
    _idtr.size = sizeof(idt_descriptor) * MAX_INTERRUPTS - 1;

    // Null out the idt
    memset((void*)&_idt[0], 0, sizeof(idt_descriptor) * MAX_INTERRUPTS);

    for (int i = 32; i < MAX_INTERRUPTS; i++) {
        i86_install_ir(i, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT,
            code_selector, (uint32_t)i86_default_handler);
    }

    install_isr();
    idt_install();
    return 0;
}

// Handle exception
void exception_handler(int exception)
{
    char* exceptions[] = {
        "Divide by 0",
        "Debug fault",
        "Nmi trap",
        "Break point trap",
        "Overflow exception",
        "bounds check fault",
        "Invalid opcode",
        "Device is not available",
        "Double fault",
        "Invalid TSS",
        "Coprocessor segment overrun",
        "Segment not present",
        "Stack fault",
        "General protection fault",
        "Page fault",
        "Unkown interrupt - reserved",
        "FPU fault",
        "Alignment check",
        "Machine check",
        "SIMD FPU fault"
    };

    if (exception > 20) { printf("exc: %d", exception); return; } // exception 21 - 32 are reserved

    printf("%s", exceptions[exception]);
    for (;;) {}
}

// Install 32 essential interrupt srevice routines on the IDT
void install_isr()
{
    i86_install_ir(0, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr0);
    i86_install_ir(1, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr1);
    i86_install_ir(2, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr2);
    i86_install_ir(3, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr3);
    i86_install_ir(4, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr4);
    i86_install_ir(5, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr5);
    i86_install_ir(6, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr6);
    i86_install_ir(7, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr7);
    i86_install_ir(8, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr8);
    i86_install_ir(9, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr9);
    i86_install_ir(10, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr10);
    i86_install_ir(11, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr11);
    i86_install_ir(12, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr12);
    i86_install_ir(13, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr13);
    i86_install_ir(14, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr14);
    i86_install_ir(15, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr15);
    i86_install_ir(16, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr16);
    i86_install_ir(17, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr17);
    i86_install_ir(18, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr18);
    i86_install_ir(19, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr19);
    i86_install_ir(20, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr20);
    i86_install_ir(21, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr21);
    i86_install_ir(22, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr22);
    i86_install_ir(23, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr23);
    i86_install_ir(24, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr24);
    i86_install_ir(25, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr25);
    i86_install_ir(26, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr26);
    i86_install_ir(27, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr27);
    i86_install_ir(28, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr28);
    i86_install_ir(29, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr29);
    i86_install_ir(30, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr30);
    i86_install_ir(31, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)isr31);
}

// Installs 16 (hardware) interrupt requests on the IDT
void install_irq() {

    i86_install_ir(32, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq0);
    i86_install_ir(33, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq1);
    i86_install_ir(34, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq2);
    i86_install_ir(35, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq3);
    i86_install_ir(36, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq4);
    i86_install_ir(37, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq5);
    i86_install_ir(38, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq6);
    i86_install_ir(39, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq7);
    i86_install_ir(40, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq8);
    i86_install_ir(41, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq9);
    i86_install_ir(42, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq10);
    i86_install_ir(43, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq11);
    i86_install_ir(44, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq12);
    i86_install_ir(45, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq13);
    i86_install_ir(46, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq14);
    i86_install_ir(47, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT, 0x8, (uint32_t)irq15);
}