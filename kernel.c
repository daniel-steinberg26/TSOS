#include "gdt.h"
#include "idt.h"


void kmain(void)
{
	i86_gdt_initialize();
	i86_idt_initialize(0x08);

	for(;;) { }
}