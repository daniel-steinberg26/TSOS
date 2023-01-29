OUTPUT_FORMAT("binary")
ENTRY (kmain)

SECTIONS
{
  /* Begin putting sections at 1 MiB, a conventional place for kernels to be
	   loaded at by the bootloader. */
	. = 0x100000;
 
	/* First put the multiboot header, as it is required to be put very early
	   early in the image or the bootloader won't recognize the file format.
	   Next we'll put the .text section. */
	_kernel_start = .;

	
	.text ALIGN (4K) : AT (ADDR (.text) - _kernel_start)
	{
		*(.text)
	}
	.rodata ALIGN (4K) : AT (ADDR (.rodata) - _kernel_start)
	{
		*(.rodata)
	}
	.data ALIGN (4K) : AT (ADDR (.data) - _kernel_start)
	{
		*(.data)
	}
	.bss ALIGN (4K) : AT (ADDR (.bss) - _kernel_start)
	{
		*(COMMON)
		*(.bss)
	}
	/* Indicates the end address of the kernel. */
	_kernel_end = .; 
}