#include "utils.h"

// Assigns the value 'val' to 'size' bytes from 'addr' address
void* memset(void* addr, uint8_t val, size_t size) {

	for (uint32_t i = 0; i < size; i++) {
		*((char*)(addr + i)) = val;
	}

	return addr;
}

// Returns the strings length
size_t strlen(const char* str) {
	
	size_t len = 0;
	for (; str[len] != 0; len++) {} // count each char till reaching a NULL terminator
	return len;
}