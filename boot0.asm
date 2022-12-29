[org 0x7C00]

[bits 16]


start:	jmp main
nop


; Prints a string
; ds=>si: 0 terminated string
print:
	pusha
	.loop:
		lodsb					; load next byte from string from SI to AL
		or			al, al		; Does AL=0?
		jz			.done		; Yep, null terminator found-bail out
		mov			ah,	0eh	    ; Nope-Print the character
		int			10h
		jmp			.loop		; Repeat until null terminator found
	.done
		popa
		ret					    ; we are done, so return


; loads the next part of the bootloader
load_stage2:

	mov ah, 0x02
	mov al, 0x01
	mov ch, 0x00
	mov cl, 0x02
	mov dh, 0x00
	mov dl, [DRIVE_NUMBER]
	int 0x13
	jc .fail    				; error
	ret							; success

	.fail:
	
		mov si, failure_message
		call print
		jmp $


main:

	mov [DRIVE_NUMBER], dl		; save boot device number stored in dl by BIOS

	; set stack
	mov sp, 0x9000

	;print loading msg
	mov si, loading_message
	call print


	; Location to read to
	mov ax, 0
	mov es, ax
	mov bx, 0x7E00

	call load_stage2

	jmp 0x7E00
 

DRIVE_NUMBER 	db 0
loading_message db "Loading TSOS...", 0x0A , 0x00
failure_message db "Faild reading sector", 0x0A , 0x00


times 510 - ($-$$) db 0			; We have to be 512 bytes. Clear the rest of the bytes with 0

dw 0xAA55						; Boot Signiture