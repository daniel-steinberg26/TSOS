[bits 32]

PD_PHY_OFFSET  equ 1000000h		; directory table entry offset
PT_PHY_OFFSET  equ 1001000h		; first page table offset
KPT_PHY_OFFSET equ 1002000h		; kernel page table offset

KERNEL_ENTRY_OFFSET equ 300h	; entry index in the pd for the kernel

KERNEL_VIR_OFFSET equ 0xc0000000	; the kernel's starting virtual address

init_paging:
	
	; Set all directory entries to not present, with read/write access
	; for 1024 entries, each 4 bytes 
	mov edi, PD_PHY_OFFSET
	mov eax, 2
	mov ecx, 1024

	rep stosd

	; Map the last directory entry to itself, this way virtual address 0xFFFFF000 will point to our directory table
	mov edi, 0x1000FFC
	mov dword [edi], PD_PHY_OFFSET
	or dword [edi], 3

	; First 4mb have to be identity mapped so the program won't fail
	mov edi, PT_PHY_OFFSET
	xor ecx, ecx				; beginning of physical memory
	xor edx, edx				; first directory entry

	call fill_table

	; Map the kernel
	mov edi, KPT_PHY_OFFSET
	xor ecx, 100h
	xor edx, KERNEL_ENTRY_OFFSET
	
	call fill_table

	; Map the VGA buffer
	add edi, 0FFCh				; Add 1023 * 4 to page offset, point to last table entry
	mov dword [edi], 0xB8003	; 0xB8000 | 3 = VGA buffer with present and write/read flags set

	; Map the stack
	sub edi, 4					; Go back to the second last entry
	mov dword [edi], 0x8F003	; 0x8E000 | 3 = Kernel stack with presenet and write/read flags set
	mov esp, 0xC03FE000			; update the stack pointer

	; The address of the current pd needs to be kept at cr3 register
	mov eax, PD_PHY_OFFSET
	mov cr3, eax

	; enable paging
	mov eax, cr0
	or 	eax, 80000000h
	mov cr0, eax

    jmp KERNEL_VIR_OFFSET


; Map a page table
; edi = pt offset, ecx = frame index, edx = pd index
fill_table:
	
	pusha
	push edx

	xor ebx, ebx

.fill:

	mov eax, 1000h			; Each page represents 4 KB
	mul ecx					; index times 4096 bytes
	or eax, 3				; set read/write and present flags

	mov dword [edi], eax
	add edi, 4				; each entry is 4 bytes
	inc ecx					; next block
	inc ebx					; count entries

	cmp ebx, 1024			; map only 1024 entries
	jl .fill

	sub edi, 1000h

	pop edx
	mov eax, 4
	mul edx
	add eax, PD_PHY_OFFSET
	mov esi, eax

	mov dword [esi], edi
	or dword [esi], 3		; set read/wrsite and present flags

	popa
	ret