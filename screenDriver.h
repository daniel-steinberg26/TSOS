#ifndef SCREENDRIVER_H
#define SCREENDRIVER_H
#include "utils.h"
#define BLACK 0
#define SPACE ' '
#define SCREEN 0xB8000
#define SCREEN_END 0xB8FA0
#define MAX_COLS 80
#define MAX_ROWS 25

extern void cleanScrean();
extern void print_string(const uint8_t color, const char* string);
extern void moveCursor(int x, int y);

#endif