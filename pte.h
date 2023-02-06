#ifndef PTE_H
#define PTE_H

#include "utils.h"


#define I86_PTE_PRESENT 1
#define I86_PTE_WRITABLE 2
#define I86_PTE_USER_MODE 4
#define I86_PTE_FRAME 0x7FFFF000


typedef uint32_t pt_entry;			//  page table entry - page


#endif