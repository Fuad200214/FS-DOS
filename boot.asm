bits 16
org 0x7C00

start:
    cld
    cli
    mov [boot_device], dl

    ; Инициализация сегментов для реального режима
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    mov ax, 0x0003
    int 0x10

    ; Чтение ядра с диска (120 секторов в память 0x7E00)
    mov ah, 0x02
    mov al, 120
    mov ch, 0
    mov dh, 0
    mov cl, 2
    mov dl, [boot_device]
    mov bx, 0x7E00
    int 0x13
    jc disk_error

    ; Сохранение параметров шрифта BIOS для функций Си
    mov ax, 0x1130
    mov bh, 0x06
    int 0x10
    mov [0x500], bp
    mov [0x502], es

    ; Включение линии A20
    in al, 0x92
    or al, 2
    out 0x92, al

    ; Загрузка GDT
    lgdt [gdt_descriptor]

    ; Переключение процессора в 32-битный защищённый режим
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    ; ИСПРАВЛЕНИЕ 1: Прыгаем через dword, чтобы принудительно включить
    ; 32-битный конвейер выполнения, ОЧИСТИТЬ КЭШ команд процессора и зайти в pmode_entry
    jmp dword 0x08:pmode_entry

[bits 32]
pmode_entry:
    ; ИСПРАВЛЕНИЕ 2: Прыгаем на адрес 0x7E00, теперь уже физически находясь
    ; в настоящем 32-битном режиме выполнения!
    jmp 0x08:0x7E00

[bits 16]
disk_error:
    cli
    hlt

boot_device: db 0

align 4
gdt_start:
    dd 0, 0

gdt_code_ring0:                     ; Селектор 0x08
    dw 0xFFFF, 0x0000
    db 0x00, 0x9A, 0xCF, 0x00

gdt_data_ring0:                     ; Селектор 0x10
    dw 0xFFFF, 0x0000
    db 0x00, 0x92, 0xCF, 0x00

gdt_code_ring3:                     ; Селектор 0x18
    dw 0xFFFF, 0x0000
    db 0x00, 0xFA, 0xCF, 0x00

gdt_data_ring3:                     ; Селектор 0x20
    dw 0xFFFF, 0x0000
    db 0x00, 0xF2, 0xCF, 0x00

gdt_tss_entry:                      ; Селектор 0x28
    dw 103                          ; Размер TSS (104 байта - 1)
    dw 0x1000                       ; База: нижние 16 бит адреса 0x1000
    db 0x00                         ; База: средние 8 бит
    db 0x89                         ; Доступ: 32-битный TSS, Ring 0, доступен
    db 0x00                         ; Флаги
    db 0x00                         ; База: верхние 8 бит

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

times 510-($-$$) db 0
dw 0xAA55
