[org 0x7C00]

[bits 16]


start:	jmp main
nop


;|=======================================OEM========================================|
OEMLable				db "TSOSBOOT"	 ;											|
BytesPerSector			dw 0x200		 ; standard 512								|
SectorsPerCluster		db 0x1			 ; cluster = sector							|
ReservedSectors			dw 0x3			 ; boot0 + boot1 take 3 sectors				|
FATables				db 0x1			 ; 1 fat									|
RootDirEntries			dw 0x200		 ; 512 directories in root					|
LogicalSectors			dw 0xFFFF		 ; 30mb of memory							|
MediaDescType			db 0xF8			 ; hard disk								|
SectorsPerFAT			dw 0xFF			 ; sectors per fat							|
SectorsPerTrack			dw 0x2			 ;											|
Heads					dw 0x2			 ; disk sides								|
HiddenSectors			dd 0x3			 ; sectors until first fat					|
LogicalSectorsDD		dd 0x0			 ; stored in the other LogicalSectors field	|
DriveNumber				db 0x80			 ; hard drive (0x80)						|
WindowsReserved			db 0x0			 ; unused									|
Signature				db 0x28			 ; hard drive								|
VolumeID				dd 0x0			 ; unused									|
VolumeLable				db "TSOS       " ; 11 random bytes							|
SystemIdentifier		db "FAT16   "	 ; 8 random bytes							|
;|==================================================================================|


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
	mov al, 0x02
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