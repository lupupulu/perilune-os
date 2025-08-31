[bits 16]
; [org 0x1000]

ap_start:
    cli
    in al, 0x92
    or al, 2
    out 0x92, al

    lgdt [ap_gdt_descriptor]

    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp 0x08:ap_protected_mode

[bits 32]
ap_protected_mode:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov eax, cr4
    or eax, 1 << 5
    mov cr4, eax

    mov eax, 0x10000
    mov cr3, eax

    mov ecx, 0xC0000080
    rdmsr
    or eax, 1 << 8
    wrmsr

    mov eax, cr0
    or eax, 1 << 31
    mov cr0, eax

    lgdt [ap_gdt64_descriptor]

    jmp 0x08:ap_long_mode

[bits 64]
ap_long_mode:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov rsp, [ap_stack_top]

    mov eax, 0xFEE00020
    mov eax, [eax]
    shr eax, 24
    mov r12d, eax

    mov r13, [cpu_count_addr]
    mov r14, [cpu_core_addr]
    mov r15, [ap_started_addr]

    xor ebx, ebx
    mov ecx, [r13]
.find_loop:
    cmp ebx, ecx
    jge .not_found

    mov rax, rbx
    imul rax, rax, 12
    add rax, r14
    mov eax, [rax + 4]

    cmp eax, r12d
    je .found

    inc ebx
    jmp .find_loop

.found:
    mov byte [r15 + rbx], 1

    lgdt [gdt_descriptor]
    lidt [idt_ptr]

    sti

.hlt_loop:
    hlt
    jmp .hlt_loop

.not_found:
    jmp .hlt_loop

ap_gdt:
    dq 0x0000000000000000
    dq 0x00CF9A000000FFFF ; code
    dq 0x00CF92000000FFFF ; data
ap_gdt_end:

ap_gdt_descriptor:
    dw ap_gdt_end - ap_gdt - 1
    dd ap_gdt

; GDT for 64-bit mode
ap_gdt64:
    dq 0x0000000000000000
    dq 0x00209A0000000000 ; code
    dq 0x0000920000000000 ; data
ap_gdt64_end:

ap_gdt64_descriptor:
    dw ap_gdt64_end - ap_gdt64 - 1
    dq ap_gdt64

ap_stack_top:
    dq 0x0000000000000000

cpu_count_addr: dq 0
cpu_core_addr: dq 0
ap_started_addr: dq 0
gdt_descriptor: 
    dw 0
    dq 0
idt_ptr:
    dw 0
    dq 0