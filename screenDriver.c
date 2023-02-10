#include "screenDriver.h"

static char* screenAddr = (char*)SCREEN;

// cleans the screen
void clean_screen() {
	for (char* i = (char*)SCREEN; i < (char*)SCREEN_END; i++) {
		*i = SPACE;
		*++i = WHITE;
	}
	screenAddr = (char*)SCREEN;
	move_cursor(0, 0);
}

// prints a string with color
void print_string(const uint8_t color, const char* string) {
	for (; *string != 0; string++, screenAddr++) {
		*screenAddr = *string;
		screenAddr++;
		*screenAddr = color;
	}
	move_cursor((((uint32_t)(screenAddr) - (uint32_t)(SCREEN)) / 2) % MAX_COLS, ((uint32_t)(screenAddr) - (uint32_t)(SCREEN)) / 2 / MAX_COLS);
}

// this function moves the cursor on the screen 
void move_cursor(uint32_t x, uint32_t y) {
	if (x >= MAX_ROWS || y >= MAX_COLS)
	{
		return;
	}
	uint16_t pos = y * MAX_COLS + x;
	screenAddr = (char*)SCREEN + 2 * pos;
	__asm__ __volatile__("mov $0x3D4, %%dx\n" "mov $0xF, %%al\n" "outb %%al, %%dx":::);
	__asm__ __volatile__("mov $0x3D5, %%dx\n" "mov %0, %%al\n" "outb %%al, %%dx":: "r"((uint8_t)(pos & 0xFF)));
	__asm__ __volatile__("mov $0x3D4, %%dx\n" "mov $0xE, %%al\n" "outb %%al, %%dx":::);
	__asm__ __volatile__("mov $0x3D5, %%dx\n" "mov %0, %%al\n" "outb %%al, %%dx":: "r"((uint8_t)((pos >> 8) & 0xFF)));
}
