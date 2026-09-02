bits 32

SECTION .text
global _start
global _clear_screen
global _inb
global _outb
extern _main
global _inw
global _outw
global _inl
global _outl

_start:
    cld
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov esp, 0x00090000    ; Выровненный стек

    ; ЯВНО ОБНУЛЯЕМ 104 байта структуры TSS по адресу 0x1000, чтобы не было GP-fault
    mov edi, 0x1000
    mov ecx, 26            ; 26 dwords = 104 байта
    xor eax, eax
    rep stosd

    ; Инициализируем структуру TSS
    mov dword [0x1004], 0x00090000 ; Стек ядра ESP0 для будущих прерываний Ring3
    mov dword [0x1008], 0x10       ; Селектор данных SS0

    ; Теперь ltr ax отработает идеально, так как в boot.asm настроен селектор 0x28!
    mov ax, 0x28
    ltr ax

    call _main

.halt_loop:
    cli
    hlt
    jmp .halt_loop

_clear_screen:
    push ebp
    mov ebp, esp
    push edi
    push ecx
    mov edi, 0xB8000
    mov ecx, 2000
.clear_loop:
    mov word [edi], 0x0720
    add edi, 2
    loop .clear_loop
    pop ecx
    pop edi
    pop ebp
    ret

_inb:
    push ebp
    mov ebp, esp
    xor eax, eax
    mov dx, [ebp + 8]
    in al, dx
    pop ebp
    ret

_outb:
    push ebp
    mov ebp, esp
    mov dx, [ebp + 8]
    mov al, [ebp + 12]
    out dx, al
    pop ebp
    ret

_inw:
    push ebp
    mov ebp, esp
    xor eax, eax
    mov dx, [ebp + 8]
    in ax, dx
    pop ebp
    ret

_outw:
    push ebp
    mov ebp, esp
    mov dx, [ebp + 8]
    mov ax, [ebp + 12]
    out dx, ax
    pop ebp
    ret

_inl:
    push ebp
    mov ebp, esp
    xor eax, eax
    mov dx, [ebp + 8]
    in eax, dx
    pop ebp
    ret

_outl:
    push ebp
    mov ebp, esp
    mov dx, [ebp + 8]
    mov eax, [ebp + 12]
    out dx, eax
    pop ebp
    ret
