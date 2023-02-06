#include "screenDriver.h"

static volatile char* screenAddr = (volatile char*)SCREEN;

// cleans the screen
void cleanScrean() {
	for (volatile char* i = (volatile char*)SCREEN; i < (volatile char*)SCREEN_END; i++)
	{
		*i = SPACE;
		*++i = BLACK;
	}
	screenAddr = (volatile char*)SCREEN;
}

// prints a string with color
void print_string(const uint8_t color, const char* string) {
	for (; *string != 0; string++, screenAddr++)
	{
		*screenAddr = *string;
		screenAddr++;
		*screenAddr = color;
	}
}

// this function moves the cursor on the screen
void moveCursor(int x, int y) {
	uint16_t pos = y * MAX_COLS + x;
	__asm__ __volatile__("mov $0x3D4, %%dx\n" "mov $0xF, %%al\n" "outb %%al, %%dx":::);
	__asm__ __volatile__("mov $0x3D5, %%dx\n" "mov %0, %%al\n" "outb %%al, %%dx":: "r"((uint8_t)(pos & 0xFF)));
	__asm__ __volatile__("mov $0x3D4, %%dx\n" "mov $0xE, %%al\n" "outb %%al, %%dx":::);
	__asm__ __volatile__("mov $0x3D5, %%dx\n" "mov %0, %%al\n" "outb %%al, %%dx":: "r"((uint8_t)((pos >> 8) & 0xFF)));
}
