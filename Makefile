all:	tsos.img

clean:
		rm $(shell find -type f -name '*.bin')

tsos.img: makeImg
		qemu-system-x86_64 tsos.img

makeImg: boot0.bin boot1.bin
		dd if=/dev/zero of=tsos.img bs=1024 count=1440
		dd if=boot0.bin of=tsos.img conv=notrunc
		dd if=boot1.bin of=tsos.img bs=512 seek=1 conv=notrunc

boot0.bin : boot0.asm
<<<<<<< Makefile
		nasm -f bin boot0.asm -o boot0.bin
		
boot1.bin : boot1.asm
		nasm -f bin boot1.asm -o boot1.bin
=======
		nasm -f bin boot0.asm -o boot0.bin
>>>>>>> Makefile
