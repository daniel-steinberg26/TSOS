#include "gdt.h"
#include "idt.h"
#include "pmm.h"
#include "vmm.h"
#include "screenDriver.h"

void kmain(void)
{
	i86_gdt_initialize();
	i86_idt_initialize(0x08);
	pmmngr_initialize();
	vmmngr_initialize();
	clean_screen();

	char* str = "Hello";
	printf("str: %s", str);

	for(;;) { }
}