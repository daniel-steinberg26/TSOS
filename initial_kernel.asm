[org 0x100000]			; Kernel starts at 1 MB

[bits 32]				; 32 bit code

stage3:

	; Set segments

	mov	ax, 0x10		; set data segments to data selector (0x10)
	mov	ds, ax
	mov	ss, ax
	mov	es, ax
	mov	esp, 90000h		; stack begins from 90000h


	; Clear screen and print success
	call clear_screen
	mov	ebx, message
	call print32

	jmp $


%include "stdio.asm"

message db  0x0A, 0x0A, "                     TSOS 32 Bit Kernel Executing", 0x0A, 0