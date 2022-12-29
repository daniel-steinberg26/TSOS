bits	16							; We are still in 16 bit Real Mode
 
org		0x7c00						; We are loaded by BIOS at 0x7C00

start:          jmp loader					; jump over OEM block


;***************************************
;	Prints a string
;	DS=>SI: 0 terminated string
;***************************************
 
print:
	pusha
	.loop:
		lodsb					; load next byte from string from SI to AL
		or			al, al		; Does AL=0?
		jz			PrintDone	; Yep, null terminator found-bail out
		mov			ah,	0eh	    ; Nope-Print the character
		int			10h
		jmp			.loop		; Repeat until null terminator found
PrintDone:
	popa
	ret					    ; we are done, so return
 
LoadStage2:

	mov ah, 0x02
	mov al, 0x01
	mov ch, 0x00
	mov cl, 0x02
	mov dh, 0x00
	mov dl, [bsDriveNumber]
	int 0x13
	jc .fail    								; error
	ret											; success

	.fail:
	
		mov si, FailureMSG
		call print
		jmp $ 


main:

	mov [bsDriveNumber], dl						; save boot device number stored in dl by BIOS

	; set stack
	mov sp, 0x9000

	;print loading msg
	mov si, LoadingMSG
	call Print


	; Location to read to
	mov ax, 0
	mov es, ax
	mov bx, 0x7E00

	call LoadStage2

	jmp 0x7E00
 

bsDriveNumber db 0
LoadingMSG db "Loading TSOS...", 0x0A , 0x00
FailureMSG db "Faild reading sector", 0x0A , 0x00


times 510 - ($-$$) db 0							; We have to be 512 bytes. Clear the rest of the bytes with 0

dw 0xAA55										; Boot Signiture