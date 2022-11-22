all:	tsos.img

clean:
		rm $(shell find -type f -name '*.bin')

my_os.img: makeImg
		qemu-system-x86_64 my_os.img

makeImg: boot0.bin
		dd if=/dev/zero of=tsos.img bs=1024 count=1440
		dd if=boot0.bin of=tsos.img conv=notrunc

boot.bin : boot0.asm
		nasm -f bin boot0.asm -o boot0.bin