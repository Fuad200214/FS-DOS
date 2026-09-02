bits 32
extern vga_lfb_address
extern find_vga_card
extern _pool
extern _mouse_x, _mouse_y
SysCall_handler:
    pushad
    cmp EAX, 48
    je .get_time
    cmp EAX, 96
    je .get_mouse_cord
    cmp EAX, 255
    je .get_VGA_address
    jne .return
.get_time:
    mov al, 0x00 ; seconds
    out 0x70, al
    in al, 0x71
    mov bl, al

    mov al, 0x02 ; minutes
    out 0x70, al
    in al, 0x71
    mov cl, al

    mov al, 0x04 ; hours
    out 0x70, al
    in al, 0x71

    mov [esp + 16], bl
    mov [esp + 24], cl
    mov [esp + 28], al
    jmp .return
.get_mouse_cord:
    call _pool
    mov edi, [_mouse_x]
    mov esi, [_mouse_y]

    mov [esp + 16], edi
    mov [esp + 24], esi
    jmp .return
.get_VGA_address:
    call find_vga_card
    mov eax, [vga_lfb_address]
    mov [esp + 16], eax
    jmp .return
.return:
    popad
    iretd


