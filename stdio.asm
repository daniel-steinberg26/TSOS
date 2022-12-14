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