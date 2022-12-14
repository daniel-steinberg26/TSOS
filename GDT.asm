LOAD_GDT:
	cli
	pusha
	lgdt [DESCRIPTORS]
	sti
	popa
	ret

GDT_START:
	null_descriptor:
	    dd 0
	    dd 0
	
	code_descriptor:
	    dw 0xFFFF					;address limit
	    dw 0						;address base
	    db 0
	    db 10011010b
	    db 11001111b
	    db 0
	
	data_descriptor:
	    dw 0xFFFF
	    dw 0
	    db 0
	    db 10011010b
	    db 11001111b
	    db 0
GDT_END:

DESCRIPTORS:
	dw GDT_END - GDT_START - 1		; size of gdt
	dd GDT_START					; base gdt address


%define NULL_DESC 0
%define CODE_DESC 0x8
%define DATA_DESC 0x10