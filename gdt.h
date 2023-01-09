#ifndef GDT_H
#define GDT_H

#include <stdint.h>

#define MAX_DESCRIPTORS                 3

#define I86_GDT_DESC_ACCESS             1           // used with virtual memory
#define I86_GDT_DESC_READABLE_WRITEABLE 2           // default is readable
#define I86_GDT_DESC_EXPANSION          4
#define I86_GDT_DESC_EXECUTABLE         8           // for code segement
#define I86_GDT_DESC_CODE_DATA          16          // default is system, else data/code
#define I86_GDT_DESC_PRIVILEGE_LEVEL_1  32  
#define I86_GDT_DESC_PRIVILEGE_LEVEL_2  64  
#define I86_GDT_DESC_PRIVILEGE_LEVEL_3  96  
#define I86_GDT_DESC_IN_MEMORY          128         // used with virtual memory

#define I86_GDT_GRAND_LIMIT_HIGH_MASK	0x0f
#define I86_GDT_DESC_GRAND_OS           16
#define I86_GDT_DESC_32_BIT             64
#define I86_GDT_DESC_GRANULARITY_4K     128


#endif