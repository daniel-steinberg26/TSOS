#ifndef HAL_H
#define HAL_H

#include "utils.h"


void outportb(uint16_t port, uint8_t value);

uint8_t inportb(uint16_t port);

void eoi();

static inline void sti() {
	__asm__("sti");
}

static inline void cli() {
	__asm__("cli");
}

#endif