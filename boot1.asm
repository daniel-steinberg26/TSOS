[org 0x7E00]

[bits 16]

main:

    ; Setup segments and stack
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax

    ; Stack : 0x9000 - 0xFFFF
    mov sp, 0x9c00

    ; Enables the 20th address line

    pusha                   ; save registers

    ; use interrupt to enable A20
    mov ax, 0x2401
    
    int 0x15

    ; check if succeeded
    jnc .success

    ; code for failure
    mov bx, err_msg
    call print16
    jmp $

    .success:
    
    popa                    ; restore registers


    ;install the GDT
    cli
    
	pusha
	lgdt [DESCRIPTORS]
	popa
    
    ; get memory size
    call get_memory_size
    jmp $

    ; Switch to protected mode
    mov eax, cr0
    or eax, 1
    mov cr0, eax
    
    jmp CODE_DESC:stage3    ; far jump to fix cs


; Files to include

%include "stdio.asm"
%include "GDT.asm"
%include "ata.asm"
%include "memory.asm"


; variables

err_msg             db 0x0A, "Failed enable A20", 0x00
size                dd 0
msg                 db 0x0A, "number: ", 5, 6, 7, " !", 0x00


[bits 32]

stage3:
    
    mov ax, DATA_DESC
    mov ds, ax
	mov ss, ax
	mov es, ax
	mov fs, ax
	mov gs, ax

    mov ebp, 90000h
    mov esp, ebp

    ; Clear screen and print success
    
    call clear_screen
    mov ebx, welcome_msg
    call print32
    
load_stage3:

    mov ebx, 18
    mov ecx, 122h
    mov edi, 0x100000
    call ata_read_s

    jmp 0x100000
    jmp $




; variables

welcome_msg         db 0x0A, "Welcome to the world of TSOS :)", 0x00