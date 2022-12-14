; Print a string to screen
; si contains the string's address

Print16:
    pusha                   ; save registers
    
    .loop:
        lodsb               ; al = [si] , load next char
        cmp al, 0           ; check for null terminator
        je .done
        mov ah, 0x0E        ; print char
        int 0x10            ; run interrupt
        jmp .loop

    .done:
        popa            ; restore registers
        ret


; constants

%define VIDMEM          0xB8000
%define COLS            80
%define ROWS            25
%define CHAR_ATTRIB     14

; VGA coordinates

posX                    db 0
posY                    db 0


; Print char to screen
; bl contains char to print

PutChar32:

    pusha                   ; save registers
    mov edi, VIDMEM         ; get pointer to video memory

    ; get current position

    xor cx, cx
    mov eax, COLS
    add eax, COLS           ; each charcter is 2 bytes
    mov cl, [posY]
    mul ecx
    push eax

    mov ecx, ROWS
    add ecx, ROWS           ; each charcter is 2 bytes
    mov eax, [posX]
    mul ecx

    pop ecx
    add eax, ecx

    add edi, eax            ; get current memory location

    ; if new line is wanted

    cmp bl, 0x0A
    je NewLine

    ; print char

    mov bh, CHAR_ATTRIB
    mov word [edi], bx

    ; next position

    inc byte [posX]
    cmp byte [posX], COLS
    je NewLine
    jmp done

    NewLine:
        mov byte [posX], 0
        inc byte [posY]

    done:
        popa            ; restore registers
        ret


; Print a string to screen
; ebx contains the string's address

Print32:

    pusha                   ; save registers
    mov edi, ebx

    .loop:
        mov bl, [edi]       ; get next char
        cmp bl, 0           ; check for null terminator
        je .done
        call PutChar32
        inc edi             ; move to next char
        jmp .loop
    
    .done:

    ; update cursor

    mov bl, [posX]
    mov bh, [posY]
    call MoveCursor

    popa                    ; restore registers
    ret