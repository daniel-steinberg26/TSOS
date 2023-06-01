all: clean makeImg 
		qemu-system-x86_64 tsos.img

run:
		qemu-system-x86_64 tsos.img -monitor stdio

debug: clean makeImg
		qemu-system-x86_64 -hda tsos.img -monitor stdio
		
clean:
		rm -f $(shell find -type f -name '*.bin')
		rm -f $(shell find -type f -name '*.o')

makeImg: boot0.bin boot1.bin kernel.bin
		dd if=/dev/zero of=tsos.img bs=1024 count=1440
		dd if=boot0.bin of=tsos.img conv=notrunc
		dd if=boot1.bin of=tsos.img bs=512 seek=1 conv=notrunc
		dd if=kernel.bin of=tsos.img bs=512 seek=290 conv=notrunc

boot0.bin : boot0.asm
		nasm -f bin boot0.asm -o boot0.bin
		
boot1.bin : boot1.asm
		nasm -f bin boot1.asm -o boot1.bin	

kernel.bin : initial_kernel.o kernel.o gdt.o isr.o irq.o idt.o utils.o pmm.o pic.o screenDriver.o pte.o pde.o vmm.o clock.o hal.o keyboard_driver.o heap.o ata.o fat16.o terminal.o
		i686-elf-gcc -T linker.ld -o kernel.bin -ffreestanding -nostdlib initial_kernel.o kernel.o utils.o gdt.o idt.o isr.o irq.o pmm.o pic.o screenDriver.o pte.o pde.o vmm.o clock.o hal.o keyboard_driver.o heap.o ata.o fat16.o terminal.o -lgcc

kernel.o : kernel.c
		i686-elf-gcc -c kernel.c -o kernel.o -std=gnu99 -ffreestanding -Wall -Wextra

gdt.o : gdt.c
		i686-elf-gcc -c gdt.c -o gdt.o -std=gnu99 -ffreestanding -Wall -Wextra

idt.o : idt.c
		i686-elf-gcc -c idt.c -o idt.o -std=gnu99 -ffreestanding -Wall -Wextra

utils.o : utils.c
		i686-elf-gcc -c utils.c -o utils.o -std=gnu99 -ffreestanding -Wall -Wextra
		
pmm.o : pmm.c
		i686-elf-gcc -c pmm.c -o pmm.o -std=gnu99 -ffreestanding -Wall -Wextra

pte.o : pte.c
		i686-elf-gcc -c pte.c -o pte.o -std=gnu99 -ffreestanding -Wall -Wextra
		
pde.o : pde.c
		i686-elf-gcc -c pde.c -o pde.o -std=gnu99 -ffreestanding -Wall -Wextra

screenDriver.o : screenDriver.c
		i686-elf-gcc -c screenDriver.c -o screenDriver.o -std=gnu99 -ffreestanding -Wall -Wextra

vmm.o : vmm.c
		i686-elf-gcc -c vmm.c -o vmm.o -std=gnu99 -ffreestanding -Wall -Wextra

hal.o : hal.c
		i686-elf-gcc -c hal.c -o hal.o -std=gnu99 -ffreestanding -Wall -Wextra

clock.o : clock.c
		i686-elf-gcc -c clock.c -o clock.o -std=gnu99 -ffreestanding -Wall -Wextra

pic.o : pic.c
		i686-elf-gcc -c pic.c -o pic.o -std=gnu99 -ffreestanding -Wall -Wextra

keyboard_driver.o : keyboard_driver.c
		i686-elf-gcc -c keyboard_driver.c -o keyboard_driver.o -std=gnu99 -ffreestanding -Wall -Wextra

heap.o : heap.c
		i686-elf-gcc -c heap.c -o heap.o -std=gnu99 -ffreestanding -Wall -Wextra

ata.o : ata.c
		i686-elf-gcc -c ata.c -o ata.o -std=gnu99 -ffreestanding -Wall -Wextra

fat16.o : fat16.c
		i686-elf-gcc -c fat16.c -o fat16.o -std=gnu99 -ffreestanding -Wall -Wextra
		
terminal.o : terminal.c
		i686-elf-gcc -c terminal.c -o terminal.o -std=gnu99 -ffreestanding -Wall -Wextra

initial_kernel.o : initial_kernel.asm
		nasm initial_kernel.asm -f elf32 -o initial_kernel.o

isr.o : isr.asm
		nasm isr.asm -f elf32 -o isr.o

irq.o : irq.asm
		nasm irq.asm -f elf32 -o irq.o