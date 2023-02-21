#include "screenDriver.h"

static uint8_t _cursor_x = 0;
static uint8_t _cursor_y = 0;
static char* _cur_pos_addr = (char*)SCREEN;

// Cleans the screen
void clean_screen() {

	for (char* i = (char*)SCREEN; i < (char*)SCREEN_END; i++) {
		*i = SPACE;
		*++i = WHITE;
	}
	_cur_pos_addr = (char*)SCREEN;
	move_cursor(0, 0);
}

// Puts the char (c) in 'color' in the current location of the cursor
void put_char(const uint8_t color, unsigned char c) {

	if (c == '\n') {
		move_cursor(0, _cursor_y + 1);
	}
	else if ((int)_cur_pos_addr != SCREEN_END) {
		*_cur_pos_addr = (uint16_t)color << 8 | c;
		_cur_pos_addr += CELL_SIZE;
		move_cursor((_cursor_x + 1) % MAX_COLS, _cursor_y + (_cursor_x / MAX_COLS));
	}
}

// prints a string with color
void print_string(const uint8_t color, const char* string) {

	for (; *string != 0; string++) {
		put_char(color, *string);
	}
}

// This function moves the cursor on the screen 
void move_cursor(uint32_t x, uint32_t y) {
	
	_cursor_x = x;
	_cursor_y = y;
	
	// in case of invalid coordinates
	if (x >= MAX_COLS || y >= MAX_ROWS)
		return;

	uint16_t pos = y * MAX_COLS + x;
	_cur_pos_addr = (char*)SCREEN + CELL_SIZE * pos;
	__asm__ __volatile__("mov $0x3D4, %%dx\n" "mov $0xF, %%al\n" "outb %%al, %%dx":::);
	__asm__ __volatile__("mov $0x3D5, %%dx\n" "mov %0, %%al\n" "outb %%al, %%dx":: "r"((uint8_t)(pos & 0xFF)));
	__asm__ __volatile__("mov $0x3D4, %%dx\n" "mov $0xE, %%al\n" "outb %%al, %%dx":::);
	__asm__ __volatile__("mov $0x3D5, %%dx\n" "mov %0, %%al\n" "outb %%al, %%dx":: "r"((uint8_t)((pos >> 8) & 0xFF)));
}
