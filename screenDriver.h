#ifndef SCREENDRIVER_H
#define SCREENDRIVER_H

#include "hal.h"
#include <stdarg.h>


#define WHITE 15
#define EMPTY ((uint16_t)WHITE << 8 | 0)

#define SCREEN 0xC03FF000
#define SCREEN_END 0xC03FFFA0

#define MAX_COLS 80
#define MAX_ROWS 25

#define FLOAT_DIGITS 1000000

#define SCREEN_BLOCKS 6

#define PAGE 0x1000


// Initializes the screen
void initialize_screen(void* buf);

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

// Moves the cursor to the former unempty cell
void cursor_step_back();

// Moves the cursor to the next cell
void cursor_step_forward();

// Advance the charachters from the cursor one cell
void push_text();

// Advance the charachters from the cursor one cell
void push_line();

// Cleans the screen from cursor to end
void clean_rest();

// Saves cursor position
void save_cursor();

// Moves the cursor to the row of the end of the printed text
void move_cursor_to_end();

// Enables the use in the cursor (turn it on)
void enable_cursor();

// Disables the use in the cursor (turn it off)
void disable_cursor();

// Scrolling the screen down and returns if it did
bool scroll_down();

// Scrolling the screen up and returns if it did
bool scroll_up();

#endif