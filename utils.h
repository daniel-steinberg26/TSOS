#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>


// Assigns the value 'val' to 'size' bytes from 'addr' address
void* memset(void* addr, uint8_t val, size_t size);

#endif