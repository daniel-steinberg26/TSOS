#ifndef IDT_H
#define IDT_H

#include <stdint.h>

#define MAX_INTERRUPTS 256

#define I86_IDT_DESC_BIT_16  6
#define I86_IDT_DESC_BIT_32  14
#define I86_IDT_DESC_RING_1  32
#define I86_IDT_DESC_RING_2  64
#define I86_IDT_DESC_RING_3  96
#define I86_IDT_DESC_PRESENT 128



#endif