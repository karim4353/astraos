section .text
bits 64
global context_switch

context_switch:
    ; Save current thread's state
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15
    mov [rdi], rsp ; Save rsp to old thread's TCB

    ; Load new thread's state
    mov rsp, [rsi] ; Load rsp from new thread's TCB
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret 
