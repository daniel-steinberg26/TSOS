[bits 16]


get_memory_size:
	
	push ecx
	push edx

	xor ecx, ecx
	xor edx, edx

	mov eax, 0xE801
	int 0x15

	; possible errors

	jc .error

	cmp ah, 0x80
	je .error

	cmp ah, 0x86
	je .error

	cmp ecx, 0
	je .use_ax

	mov eax, ecx
	mov ebx, edx

	.use_ax:
	
	mov ecx, eax						; ecx = 1KB blocks between 1MB to 16MB
	mov eax, 64
	mul ebx								; eax = 1KB blocks above 16MB
	add eax, ecx
	add eax, 1024						; eax = memory size

	pop edx
	pop ecx

	ret

	.error:
		mov edi, error_msg
		call print16
		jmp $


; variables

error_msg		db "Faild getting the memory size", 0x0A, 0x00