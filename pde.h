#ifndef PDE_H
#define PDE_H

#include "utils.h"


#define I86_PDE_PRESENT 1
#define I86_PDE_WRITABLE 2
#define I86_PDE_USER_MODE 4
#define I86_PDE_4MB_PAGES 128
#define I86_PDE_FRAME 0x7FFFF000


typedef uint32_t pd_entry;			//  page directory entry


#endif