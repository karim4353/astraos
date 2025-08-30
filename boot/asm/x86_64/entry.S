section .text
bits 64
global long_mode_start
extern kernel_main

long_mode_start:
    mov ax, 0                   ; Set data segments to null
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov rsp, stack_top          ; Set stack pointer
    call kernel_main            ; Call C kernel entry
    hlt                         ; Halt if kernel returns

section .bss
align 4096
stack_bottom:
    resb 16384
stack_top:
