#include "hal.h"

void outportb(uint16_t port, uint8_t value) {
	__asm__ __volatile__("outb %%al, %%dx" : : "d"(port), "a"(value));
}

uint8_t inportb(uint16_t port)
{
	uint8_t ret = 0;
	__asm__ __volatile__("inb %%dx, %%al" : "=a"(ret) : "d"(port));
	return ret;
}

void outportw(uint16_t port, uint16_t value) {
	__asm__ __volatile__("outw %%ax, %%dx" : : "d"(port), "a"(value));
}

uint16_t inportw(uint16_t port)
{
	uint16_t ret = 0;
	__asm__ __volatile__("inw %%dx, %%ax" : "=a"(ret) : "d"(port));
	return ret;
}

void eoi() {

	outportb(0x20, 0x20);
	outportb(0xA0, 0x20);
}