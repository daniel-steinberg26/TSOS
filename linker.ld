OUTPUT_FORMAT("binary")
ENTRY (kmain)

SECTIONS
{
  /* Begin putting sections at 1 MiB, a conventional place for kernels to be
	   loaded at by the bootloader. */
	. = 0x100000;
 
	. = 0xC0000000;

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