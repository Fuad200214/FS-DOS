bits 32
extern _pool
extern _mouse_x, _mouse_y
extern _createFile
extern _createDirectory
SysCall_handler:
    pushad
    cmp EAX, 48
    je .get_time
    cmp EAX, 149
    je .turn_grathic
    cmp EAX, 37
    je .create_file
    cmp EAX, 32
    je .create_dir
    cmp EAX, 150
    je .draw_pixel
    cmp EAX, 80
    je .get_async_keyboard
    jne .return
.get_time:
    mov al, 0x00 ; seconds
    out 0x70, al
    in al, 0x71
    movzx ebx, al

    mov al, 0x02 ; minutes
    out 0x70, al
    in al, 0x71
    movzx ecx, al

    mov al, 0x04 ; hours
    out 0x70, al
    in al, 0x71
    movzx edx, al
    mov [esp + 16], ebx
    mov [esp + 24], ecx
    mov [esp + 28], edx
    jmp .return
.turn_grathic:
    mov edi, 0x01000000
    mov ecx, 777600
    xor eax, eax
    rep stosd
    mov eax, 1
    mov [esp + 28], eax
    jmp .return
.create_file:
    mov ebp, esp
    mov edx, [ebp + 20]
    mov ecx, [ebp + 24]
    push edx
    push ecx
    call _createFile
    add esp, 8
    mov eax, 1
    mov [ebp + 28], eax
    jmp .return
.create_dir:
    mov ebp, esp
    mov edx, [ebp + 24]
    push edx
    call _createDirectory
    add esp, 4
    mov eax, 1
    mov [ebp + 28], eax
    jmp .return
.draw_pixel:
    mov ebp, esp
    mov ebx, [ebp + 16]
    mov ecx, [ebp + 24]
    mov edx, [ebp + 20]
    imul ecx, 1080
    add ecx, ebx
    shl ecx, 2
    mov edi, 0x01000000
    add edi, ecx
    mov [edi], edx
    jmp .return
.get_async_keyboard:
    mov ebp, esp
    in al, 0x64
    and al, 1
    jz .no_key
    in al, 0x60
    test al, 0x80
    jnz .no_key
    movzx eax, al
    mov [esp + 28], eax
    jmp .return
.no_key:
    xor eax, eax
    mov [esp + 28], eax
    jmp .return
.return:
    popad
    iretd


