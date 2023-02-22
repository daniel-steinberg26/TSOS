#include "gdt.h"
#include "idt.h"
#include "pmm.h"
#include "vmm.h"

void kmain(void)
{
	i86_gdt_initialize();
	i86_idt_initialize(0x08);
	pmmngr_initialize();
	vmmngr_initialize();

	for(;;) { }
}