[extern rtc_handler]

global irq_rtc
irq_rtc:
	pushad
	cld
	call rtc_handler
	popad
	iret

[extern keyboard_handler]

global irq_keyboard
irq_keyboard:
	pushad
	cld
	call keyboard_handler
	popad
	iret

[extern eoi]

global irq0
irq0:
	pushad
	cld
	push 0
	call eoi
	add esp, 4
	popad
	iret

global irq1
irq1:
    pushad
    cld
    push 1
    call eoi
    add esp, 4
    popad
    iret

global irq2
irq2:
    pushad
    cld
    push 2
    call eoi
    add esp, 4
    popad
    iret

global irq3
irq3:
    pushad
    cld
    push 3
    call eoi
    add esp, 4
    popad
    iret

global irq4
irq4:
    pushad
    cld
    push 4
    call eoi
    add esp, 4
    popad
    iret

global irq5
irq5:
    pushad
    cld
    push 5
    call eoi
    add esp, 4
    popad
    iret    

global irq6
irq6:
    pushad
    cld
    push 6
    call eoi
    add esp, 4
    popad
    iret

global irq7
irq7:
    pushad
    cld
    push 7
    call eoi
    add esp, 4
    popad
    iret

global irq8
irq8:
    pushad
    cld
    push 8
    call eoi
    add esp, 4
    popad
    iret

global irq9
irq9:
    pushad
    cld
    push 9
    call eoi
    add esp, 4
    popad
    iret

global irq10
irq10:
    pushad
    cld
    push 10
    call eoi
    add esp, 4
    popad
    iret

global irq11
irq11:
    pushad
    cld
    push 11
    call eoi
    add esp, 4
    popad
    iret

global irq12
irq12:
    pushad
    cld
    push 12
    call eoi
    add esp, 4
    popad
    iret

global irq13
irq13:
    pushad
    cld
    push 13
    call eoi
    add esp, 4
    popad
    iret

global irq14
irq14:
    pushad
    cld
    push 14
    call eoi
    add esp, 4
    popad
    iret

global irq15
irq15:
    pushad
    cld
    push 15
    call eoi
    add esp, 4
    popad
    iret