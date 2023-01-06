all: makeImg 
		qemu-system-x86_64 tsos.img

debug: makeImg
		qemu-system-x86_64 -hda tsos.img -monitor stdio
		
clean:
		rm $(shell find -type f -name '*.bin')

makeImg: boot0.bin boot1.bin initial_kernel.bin
		dd if=/dev/zero of=tsos.img bs=1024 count=1440
		dd if=boot0.bin of=tsos.img conv=notrunc
		dd if=boot1.bin of=tsos.img bs=512 seek=1 conv=notrunc
		dd if=initial_kernel.bin of=tsos.img bs=512 seek=290 conv=notrunc

boot0.bin : boot0.asm
		nasm -f bin boot0.asm -o boot0.bin
		
boot1.bin : boot1.asm
		nasm -f bin boot1.asm -o boot1.bin

initial_kernel.bin : initial_kernel.asm
		nasm -f bin initial_kernel.asm -o initial_kernel.bin