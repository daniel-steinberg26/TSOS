
[extern exception_handler]

global isr0
isr0:
    pushad
    cld
    push 0
    call exception_handler
    add esp, 4
    popad
    iret

global isr1
isr1:
    pushad
    cld
    push 1
    call exception_handler
    add esp, 4
    popad
    iret

global isr2
isr2:
    pushad
    cld
    push 2
    call exception_handler
    add esp, 4
    popad
    iret

global isr3
isr3:
    pushad
    cld
    push 3
    call exception_handler
    add esp, 4
    popad
    iret

global isr4
isr4:
    pushad
    cld
    push 4
    call exception_handler
    add esp, 4
    popad
    iret

global isr5
isr5:
    pushad
    cld
    push 5
    call exception_handler
    add esp, 4
    popad
    iret    

global isr6
isr6:
    pushad
    cld
    push 6
    call exception_handler
    add esp, 4
    popad
    iret

global isr7
isr7:
    pushad
    cld
    push 7
    call exception_handler
    add esp, 4
    popad
    iret

global isr8
isr8:
    pushad
    cld
    push 8
    call exception_handler
    add esp, 4
    popad
    iret

global isr9
isr9:
    pushad
    cld
    push 9
    call exception_handler
    add esp, 4
    popad
    iret

global isr10
isr10:
    pushad
    cld
    push 10
    call exception_handler
    add esp, 4
    popad
    iret

global isr11
isr11:
    pushad
    cld
    push 11
    call exception_handler
    add esp, 4
    popad
    iret

global isr12
isr12:
    pushad
    cld
    push 12
    call exception_handler
    add esp, 4
    popad
    iret

global isr13
isr13:
    pushad
    cld
    push 13
    call exception_handler
    add esp, 4
    popad
    iret

global isr14
isr14:
    pushad
    cld
    push 14
    call exception_handler
    add esp, 4
    popad
    iret

global isr15
isr15:
    pushad
    cld
    push 15
    call exception_handler
    add esp, 4
    popad
    iret

global isr16
isr16:
    pushad
    cld
    push 16
    call exception_handler
    add esp, 4
    popad
    iret

global isr17
isr17:
    pushad
    cld
    push 17
    call exception_handler
    add esp, 4
    popad
    iret

global isr18
isr18:
    pushad
    cld
    push 18
    call exception_handler
    add esp, 4
    popad
    iret

global isr19
isr19:
    pushad
    cld
    push 19
    call exception_handler
    add esp, 4
    popad
    iret

global isr20
isr20:
    pushad
    cld
    push 20
    call exception_handler
    add esp, 4
    popad
    iret

global isr21
isr21:
    pushad
    cld
    push 21
    call exception_handler
    add esp, 4
    popad
    iret

global isr22
isr22:
    pushad
    cld
    push 22
    call exception_handler
    add esp, 4
    popad
    iret

global isr23
isr23:
    pushad
    cld
    push 23
    call exception_handler
    add esp, 4
    popad
    iret

global isr24
isr24:
    pushad
    cld
    push 24
    call exception_handler
    add esp, 4
    popad
    iret

global isr25
isr25:
    pushad
    cld
    push 25
    call exception_handler
    add esp, 4
    popad
    iret

global isr26
isr26:
    pushad
    cld
    push 26
    call exception_handler
    add esp, 4
    popad
    iret

global isr27
isr27
    pushad
    cld
    push 27
    call exception_handler
    add esp, 4
    popad
    iret

global isr28
isr28
    pushad
    cld
    push 28
    call exception_handler
    add esp, 4
    popad
    iret

global isr29
isr29
    pushad
    cld
    push 29
    call exception_handler
    add esp, 4
    popad
    iret

global isr30
isr30
    pushad
    cld
    push 30
    call exception_handler
    add esp, 4
    popad
    iret

global isr31
isr31
    pushad
    cld
    push 31
    call exception_handler
    add esp, 4
    popad
    iret