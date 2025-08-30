section .multiboot
align 8
multiboot_header:
    dd 0xe85250d6               ; Magic number (MULTIBOOT2)
    dd 0                        ; Architecture (0 = i386/x86_64)
    dd multiboot_header_end - multiboot_header ; Header length
    dd -(0xe85250d6 + 0 + (multiboot_header_end - multiboot_header)) ; Checksum
    dw 0                        ; End tag
    dw 0
    dd 8
multiboot_header_end:

section .text
bits 32
global start
extern long_mode_start

start:
    mov esp, stack_top          ; Set up stack
    call check_multiboot
    call check_cpuid
    call check_long_mode
    call setup_page_tables
    call enable_paging
    lgdt [gdt64.pointer]        ; Load GDT
    jmp gdt64.code:long_mode_start

check_multiboot:
    cmp eax, 0x36d76289
    jne .no_multiboot
    ret
.no_multiboot:
    mov al, 'M'
    jmp error

check_cpuid:
    pushfd
    pop eax
    mov ecx, eax
    xor eax, 1 << 21
    push eax
    popfd
    pushfd
    pop eax
    cmp eax, ecx
    je .no_cpuid
    ret
.no_cpuid:
    mov al, 'C'
    jmp error

check_long_mode:
    mov eax, 0x80000001
    cpuid
    test edx, 1 << 29
    jz .no_long_mode
    ret
.no_long_mode:
    mov al, 'L'
    jmp error

setup_page_tables:
    mov eax, p4_table
    or eax, 0b11                ; Present + writable
    mov [p4_table], eax
    mov eax, p3_table
    or eax, 0b11
    mov [p4_table + 8], eax
    mov eax, p2_table
    or eax, 0b11
    mov [p3_table], eax
    mov ecx, 0
.map_p2_table:
    mov eax, 0x200000           ; 2MiB pages
    mul ecx
    or eax, 0b10000011          ; Present + writable + huge
    mov [p2_table + ecx * 8], eax
    inc ecx
    cmp ecx, 512
    jne .map_p2_table
    ret

enable_paging:
    mov eax, p4_table
    mov cr3, eax
    mov eax, cr4
    or eax, 1 << 5              ; Enable PAE
    mov cr4, eax
    mov ecx, 0xC0000080
    rdmsr
    or eax, 1 << 8              ; Enable long mode
    wrmsr
    mov eax, cr0
    or eax, 1 << 31             ; Enable paging
    mov cr0, eax
    ret

error:
    mov dword [0xb8000], 0x4f524f45
    mov dword [0xb8004], 0x4f3a4f20
    mov byte  [0xb8008], al
    hlt

section .bss
align 4096
p4_table:
    resb 4096
p3_table:
    resb 4096
p2_table:
    resb 4096
stack_bottom:
    resb 16384
stack_top:

section .rodata
gdt64:
    dq 0                        ; Null descriptor
.code: equ $ - gdt64
    dq (1 << 43) | (1 << 44) | (1 << 47) | (1 << 53) ; Code segment
.pointer:
    dw $ - gdt64 - 1
    dq gdt64
