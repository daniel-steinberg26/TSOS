[bits 16]

; Print a string to screen
; si contains the string's address

print16:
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


[bits 32]

; constants

%define VIDMEM          0xB8000
%define COLS            80
%define ROWS            25
%define CHAR_ATTRIB     15

; VGA coordinates

posX                    db 0
posY                    db 0


; Print char to screen
; bl contains char to print

put_char32:

    pusha                   ; save registers
    mov edi, VIDMEM         ; get pointer to video memory

    ; get current position

    xor eax, eax
    mov ecx, COLS
    add ecx, COLS           ; each charcter is 2 bytes
    mov al, byte [posY]
    mul ecx
    
    xor ecx, ecx
    mov cl, byte [posX]
    add cl, byte [posX]     ; each charcter is 2 bytes

    add eax, ecx

    add edi, eax            ; get current memory location

    ; if new line is wanted

    cmp bl, 0x0A
    je new_line

    ; print char

    mov bh, CHAR_ATTRIB
    mov word [edi], bx

    ; next position

    inc byte [posX]
    cmp byte [posX], COLS
    jne done

    new_line:
        mov byte [posX], 0
        inc byte [posY]
        
    done:
        popa            ; restore registers
        ret


; Print a string to screen
; ebx contains the string's address

print32:

    pusha                   ; save registers
    mov edi, ebx

    .loop:
        mov bl, [edi]       ; get next char
        cmp bl, 0           ; check for null terminator
        je .done
        call put_char32
        inc edi             ; move to next char
        jmp .loop
    
    .done:

    ; update cursor

    mov bl, byte [posX]
    mov bh, byte [posY]
    call move_cursor

    popa                    ; restore registers
    ret


; Move cursor location on screen
; bl contains x coordinate, bh contains y coordinate 

move_cursor:

    pusha                   ; save registers

    xor eax, eax

    ; get current position

    mov al, COLS
    mul bh                  ; ax = y * COLS(25)
    xor bh, bh
    add ax, bx              ; ax += x
    mov bx, ax


    mov al, 0x0F            ; low byte
    mov dx, 0x03D4
    out dx, al
    mov dx, 0x03D5
    mov al, bl
    out dx, al          ; write new low byte of cursor location

    mov al, 0x0E            ; high byte
    mov dx, 0x03D4
    out dx, al
    mov dx, 0x03D5
    mov al, bh
    out dx, al          ; write new low byte of cursor location

    mov [posX], bl
    mov [posY], bh

    popa                    ; restore registers
    ret


; Clear screen

clear_screen:

    pusha                   ; save registers

    ; clean screen

    mov byte [posX], 0
    mov byte [posY], 0

    mov ecx, COLS
    mov eax, ROWS
    mul ecx
    mov ecx, eax
    mov bl, ' '
    xor bh, bh
    
    clean:
        call put_char32
        loop clean

    ; set cursor to the begining of the screen

    xor bx, bx
    call move_cursor


    popa                    ; restore registers
    ret