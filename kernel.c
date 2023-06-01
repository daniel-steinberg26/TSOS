#include "gdt.h"
#include "vmm.h"
#include "pic.h"
#include "clock.h"
#include "keyboard_driver.h"
#include "terminal.h"

void kmain(void)
{
	clean_screen();
	i86_gdt_initialize();
	i86_idt_initialize(0x08);
	pmmngr_initialize();
	vmmngr_initialize();
	initialize_pic();
	initialize_clock();
	initialize_keyboard();
	heap_initialize();
	initialize_fat();	
	initialize_terminal();

	for(;;) { }
}