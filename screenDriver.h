#ifndef SCREENDRIVER_H
#define SCREENDRIVER_H
#include "utils.h"
#define WHITE 15
#define SPACE ' '
#define SCREEN 0xB8000
#define SCREEN_END 0xB8FA0
#define MAX_COLS 80
#define MAX_ROWS 25

// cleans the screen
extern void clean_screen();

// prints a string with color
extern void print_string(const uint8_t color, const char* string);

// moves the cursor to a different position on the sacreen 
extern void move_cursor(uint32_t x, uint32_t y);

#endif