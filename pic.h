#ifndef PIC_H
#define PIC_H

#include "screenDriver.h"

#define ICW1 0x11

#define PIC_1_CTRL 0x20   // Primary PIC control register
#define PIC_2_CTRL 0xA0   // Secondary PIC control register 

#define PIC_1_DATA 0x21   // Primary PIC data register
#define PIC_2_DATA 0xA1   // Secondary PIC data register 

#define IVT_1_BASE 0x20   // Primary IRQ base address in IVT
#define IVT_2_BASE 0x28   // Secondary IRQ base address in IVT


void initialize_pic();

#endif