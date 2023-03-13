#include "gdt.h"
#include "vmm.h"
#include "pic.h"
#include "clock.h"
#include "keyboard_driver.h"
#include "heap.h"

void kmain(void)
{
	i86_gdt_initialize();
	i86_idt_initialize(0x08);
	clean_screen();
	pmmngr_initialize();
	vmmngr_initialize();
	initialize_pic();
	initialize_clock();
	initialize_keyboard();
	heap_initialize();

	printf("\nstart:\n");
	uint32_t* c = (uint32_t*)kmalloc(3900);
	printf("c: %x\n", c);
	uint32_t* b = (uint32_t*)kmalloc(300);
	printf("b: %x\n", b);
	*b = 10;
	b++;
	*b = 20;
	b++;
	*b = 30;
	b++;
	*b = 40;
	printf("%d |", *b);
	b--;
	printf("%d |", *b);
	b--;
	printf("%d |", *b);
	b--;
	printf("%d |", *b);
	b--;
	printf("%% : %x\n", pmmngr_alloc_block());
	uint32_t* d = (uint32_t*)kmalloc(4000);
	printf("d: %x\n", d);
	uint32_t* h = (uint32_t*)kmalloc(100);
	printf("h: %x\n", h);
	free(d);
	d = (uint32_t*)kmalloc(100);
	printf("d: %x\n", d);
	uint32_t* w = (uint32_t*)kmalloc(10);
	printf("w: %x\n", w);
	printf("%% : %x\n", pmmngr_alloc_block());
	w = krealloc(w, 20);
	printf("w: %x\n", w);
	uint32_t* q = (uint32_t*)kmalloc(10);
	printf("q: %x\n", q);
	for(;;) { }
}