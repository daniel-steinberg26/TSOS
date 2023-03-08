#ifndef SCREENDRIVER_H
#define SCREENDRIVER_H

#include "hal.h"
#include <stdarg.h>


#define WHITE 15
#define EMPTY (uint16_t)WHITE << 8 | 0

#define SCREEN 0xB8000
#define SCREEN_END 0xB8FA0

#define MAX_COLS 80
#define MAX_ROWS 25

#define CELL_SIZE 2
#define FLOAT_DIGITS 1000000


// cleans the screen
void clean_screen();

// Puts the char (c) in 'color' in the current location of the cursor
void put_char(const uint8_t color, unsigned char c);

// prints a string with color
void print_string(const uint8_t color, const char* string);

// moves the cursor to a different position on the sacreen 
void move_cursor(uint32_t x, uint32_t y);

// Prints a string (and other values) in the current location of the cursor
void printf(const char* str, ...);

// Removes the last character entered
void remove_char();

#endif