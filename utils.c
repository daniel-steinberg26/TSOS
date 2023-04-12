#include "utils.h"

// Assigns the value 'val' to 'size' bytes from 'addr' address
void* memset(void* addr, uint8_t val, size_t size) {

	for (uint32_t i = 0; i < size; i++) {
		*((char*)(addr + i)) = val;
	}

	return addr;
}

// Copy 'size' memory from 'src' address to 'dst' address 
void memcpy(void* dst, void* src, size_t size) {
	
	for (; size > 0; size--) {
		*(uint8_t*)dst++ = *(uint8_t*)src++;
	}
}

// Returns the strings length
size_t strlen(const char* str) {
	
	size_t len = 0;
	for (; str[len] != 0; len++) {} // count each char till reaching a NULL terminator
	return len;
}

// Converts int to string
char* itoa(unsigned int value, size_t base) {

	static char buf[SIZE] = { 0 };
	size_t i = 0;

	// if the value is zero just return "0"
	if (value == 0)
		return "0";

	// can't convert from bases bigger than 16 / hexadecimal
	if (base > HEX)
		return NULL;

	// for each digit put its equivalent char in the string (from less significant to more)
	for (i = SIZE - 2; value > 0; i--, value /= base) {
		buf[i] = "0123456789ABCDEF"[value % base];
	}

	return &buf[i+1];
}

// Copies the src string to the end of dest
char* strcat(char* dest, const char* src) {

	size_t dest_len = strlen(dest);
	size_t src_len = strlen(src);

	for (uint32_t i = 0; i < src_len; i++) {
		dest[dest_len + i] = src[i];
	}
	dest[dest_len + src_len] = 0;

	return dest;
}

// Copies the src string to the end of dest until it reaches the 'terminator' in src
char* strcattil(char* dest, const char* src, const char terminator) {

	size_t dest_len = strlen(dest);
	size_t src_len = strlen(src);
	uint32_t i = 0;

	for (i = 0; i < src_len && src[i] != terminator; i++) {
		dest[dest_len + i] = src[i];
	}
	dest[dest_len + i] = 0;

	return src + i;
}

// Compares two strings and returns 0 if the strings are the same
int32_t strcmp(const char* str1, const char* str2) {

	while (*str1 && *str2 && *str1 == *str2) { str1++; str2++; }

	if (*str1 > * str2)
		return 1;
	
	if (*str1 < * str2)
		return -1;

	return 0;
}

// Returns if the strings are the same until some char or NULL
bool strcmptil(const char* str1, const char* str2, const char terminator) {
	
	while (*str1 && *str2 && *str1 == *str2 && *str1 != terminator) { str1++; str2++; }

	return (*str1 == *str2) || (*str1 == terminator && !(*str2)) || (*str2 == terminator && !(*str1));
}
