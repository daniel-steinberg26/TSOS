#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>


#define DEC 10
#define HEX 16
#define SIZE 32


// Assigns the value 'val' to 'size' bytes from 'addr' address
void* memset(void* addr, uint8_t val, size_t size);

// Copy 'size' memory from 'src' address to 'dst' address 
void memcpy(void* dst, void* src, size_t size);

// Returns the strings length
size_t strlen(const char* str);

// Converts int to string
char* itoa(unsigned int value, size_t base);

// Copies the src string to the end of dest
char* strcat(char* dest, const char* src);

// Copies the src string to the end of dest until it reaches the 'terminator' in src
char* strcattil(char* dest, const char* src, const char terminator);

// Compares two strings and returns 0 if the strings are the same
int32_t strcmp(const char* str1, const char* str2);

// Returns if the strings are the same until some char or NULL
bool strcmptil(const char* str1, const char* str2, const char terminator);

#endif