bits 32
extern _pool
extern _mouse_x, _mouse_y
SysCall_handler:
    pushad
    cmp EAX, 48
    je .get_time
    cmp EAX, 149
    je .turn_grathic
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
.return:
    popad
    iretd


