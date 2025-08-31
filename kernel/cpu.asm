
section .rodata

; GDT
gdt_start:
    dq 0x0000000000000000

; Kernel Code
gdt_code:
    dw 0xFFFF ; limit 15:0
    dw 0x0000 ; base 15:0
    db 0x00 ; base 23:16
    db 0b10011010 ; P=1, DPL=00, S=1, Type=1010 (R-X)
    db 0b10101111 ; G=1, D/B=1, L=1 (64bit), AVL=0, limit 19:16=0xF
    db 0x00

; Kernel Data
gdt_data:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0b10010010
    db 0b11001111
    db 0x00

; User Code
gdt_user_code:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0b11111010
    db 0b10101111
    db 0x00

; User Data
gdt_user_data:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0b11110010 ; DPL=11
    db 0b11001111
    db 0x00

; TSS
tss_desc:
    dw 104
    dw 0
    db 0
    db 0b10001001
    db 0b00000000
    db 0
    dd 0
    dd 0

gdt_end:

gdt_descriptor:
    dw gdt_end-gdt_start-1
    dq gdt_start

struc idt_entry
    .offset_low: resw 1
    .selector: resw 1
    .ist: resb 1
    .flags: resb 1
    .offset_mid: resw 1
    .offset_high: resd 1
    .reserved: resd 1
endstruc

idt_ptr:
    dw 256*idt_entry_size-1
    dq idt
idt_entry_size equ 16

section .bss
align 16
tss_base: resb 104
idt:
    resb 256*idt_entry_size
idt_end:

section .text
global gdt_init
global tss_init
global idt_init
global enable_interrupts
global disable_interrupts
global isr_common_stub
global irq_common_stub
global enable_syscall
extern interrupt_handler
extern syscall_handler

%macro ISR_NOERRCODE 1
global isr%1
isr%1:
    cli
    push 0
    push %1
    jmp isr_common_stub
%endmacro

%macro ISR_ERRCODE 1
global isr%1
isr%1:
    cli
    push %1
    jmp isr_common_stub
%endmacro

%macro IRQ 2
global irq%1
irq%1:
    cli
    push 0
    push %2
    jmp irq_common_stub
%endmacro

ISR_NOERRCODE 0 ; Divide by zero
ISR_NOERRCODE 1 ; Debug
ISR_NOERRCODE 2 ; NMI
ISR_NOERRCODE 3 ; Breakpoint
ISR_NOERRCODE 4 ; Overflow
ISR_NOERRCODE 5 ; Bounds check
ISR_NOERRCODE 6 ; Invalid opcode
ISR_NOERRCODE 7 ; Device not available
ISR_ERRCODE 8 ; Double fault
ISR_NOERRCODE 9 ; Coprocessor overrun
ISR_ERRCODE 10 ; Invalid TSS
ISR_ERRCODE 11 ; Segment not present
ISR_ERRCODE 12 ; Stack fault
ISR_ERRCODE 13 ; General protection
ISR_ERRCODE 14 ; Page fault
ISR_NOERRCODE 15 ; Reserved
ISR_NOERRCODE 16 ; Floating point
ISR_ERRCODE 17 ; Alignment check
ISR_NOERRCODE 18 ; Machine check
ISR_NOERRCODE 19 ; SIMD floating point

ISR_NOERRCODE 20  ; Virtualization exception
ISR_NOERRCODE 21  ; Control protection exception
ISR_NOERRCODE 22  ; Reserved
ISR_NOERRCODE 23  ; Reserved
ISR_NOERRCODE 24  ; Reserved
ISR_NOERRCODE 25  ; Reserved
ISR_NOERRCODE 26  ; Reserved
ISR_NOERRCODE 27  ; Reserved
ISR_NOERRCODE 28  ; Hypervisor injection exception
ISR_NOERRCODE 29  ; VMM communication exception
ISR_ERRCODE 30  ; Security exception
ISR_NOERRCODE 31  ; Reserved

; IRQ (32-47)
IRQ 0,32 ; System timer
IRQ 1,33 ; Keyboard
IRQ 2,34 ; Cascade
IRQ 3,35 ; COM2
IRQ 4,36 ; COM1
IRQ 5,37 ; LPT2
IRQ 6,38 ; Floppy
IRQ 7,39 ; LPT1
IRQ 8,40 ; CMOS clock
IRQ 9,41 ; Free/SCSI
IRQ 10,42 ; Free/SCSI
IRQ 11,43 ; Free/SCSI
IRQ 12,44 ; PS2 mouse
IRQ 13,45 ; FPU
IRQ 14,46 ; Primary IDE
IRQ 15,47 ; Secondary IDE

isr_common_stub:
    push rax
    push rbx
    push rcx
    push rdx
    push rsi
    push rdi
    push rbp
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15

    mov rdi, rsp
    call interrupt_handler

    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rbp
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax

    add rsp,16

    sti
    iretq

irq_common_stub:
    push rax
    push rbx
    push rcx
    push rdx
    push rsi
    push rdi
    push rbp
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15

    mov rdi, rsp
    call interrupt_handler

    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rbp
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax

    add rsp,16

    sti
    iretq

gdt_init:
    lea rdi,[rel tss_base]
    mov rax,rdi
    mov word [tss_desc+2],ax
    shr rax,16
    mov byte [tss_desc+4],al
    shr rax,8
    mov byte [tss_desc+7],al
    shr rax,8
    mov dword [tss_desc+8],eax
    lgdt [gdt_descriptor]
    mov ax,0x10
    mov ds,ax
    mov es,ax
    mov fs,ax
    mov gs,ax
    mov ss,ax
    push 0x08
    lea rax,[rel .reload_cs]
    push rax
    retfq
.reload_cs:
    ret

tss_init:
    mov rax,tss_base
    mov qword [rax+4],0x00100000
    mov word [rax+8],0x10
    mov word [rax+102],0xFFFF
    mov ax,0x28
    ltr ax
    ret

idt_init:
    ; Clear IDT
    mov rdi,idt
    mov rcx,256*idt_entry_size/8
    xor rax,rax
    rep stosq
    ; Set exception handlers (0-31)
    %assign i 0
    %rep 32
        mov rax,isr%+i
        mov [idt+i*idt_entry_size+idt_entry.offset_low],ax
        shr rax,16
        mov [idt+i*idt_entry_size+idt_entry.offset_mid],ax
        shr rax,16
        mov [idt+i*idt_entry_size+idt_entry.offset_high],eax
        mov word [idt+i*idt_entry_size+idt_entry.selector],0x08
        mov byte [idt+i*idt_entry_size+idt_entry.ist],0
        mov byte [idt+i*idt_entry_size+idt_entry.flags],0x8E
        %assign i i+1
    %endrep
    ; Set IRQ handlers (32-47)
    %assign i 0
    %rep 16
        mov rax,irq%+i
        mov [idt+(i+32)*idt_entry_size+idt_entry.offset_low],ax
        shr rax,16
        mov [idt+(i+32)*idt_entry_size+idt_entry.offset_mid],ax
        shr rax,16
        mov [idt+(i+32)*idt_entry_size+idt_entry.offset_high],eax
        mov word [idt+(i+32)*idt_entry_size+idt_entry.selector],0x08
        mov byte [idt+(i+32)*idt_entry_size+idt_entry.ist],0
        mov byte [idt+(i+32)*idt_entry_size+idt_entry.flags],0x8E
        %assign i i+1
    %endrep
    ; Load IDT
    lidt [rel idt_ptr]
    ret

; ===================== Interrupt Control Functions =====================

enable_interrupts:
    sti
    ret

disable_interrupts:
    cli
    ret

syscall_entry:
    swapgs
    mov [gs:0], rsp
    mov rsp, [gs:8]

    push rcx
    push r11
    push rbp
    push rbx
    push r12
    push r13
    push r14
    push r15

    mov rdi, rax
    mov rsi, rdi
    mov rdx, rsi
    mov rcx, rdx
    mov r8, r10
    mov r9, r8
    call syscall_handler

    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    pop rbp
    pop r11
    pop rcx

    swapgs
    o64 sysret

enable_syscall:
    ; IA32_STAR 
    ; (CS = 0x08, SS = 0x10 for kernel; CS = 0x1B | 3, SS = 0x23 | 3 for user)
    mov ecx, 0xC0000081
    mov edx, 0x00180008
    xor eax, eax
    wrmsr

    ; IA32_LSTAR (syscall_entry)
    mov ecx, 0xC0000082
    lea rax, [rel syscall_entry]
    mov rdx, rax
    shr rdx, 32
    wrmsr

    ; IA32_FMASK (IF)
    mov ecx, 0xC0000084
    mov eax, 0x200
    xor edx, edx
    wrmsr

    ; syscall (EFER.SCE)
    mov ecx, 0xC0000080
    rdmsr
    or eax, 1
    wrmsr
    ret

extern cpu_count
extern cpu_core
extern ap_started
extern ap_stacks
extern lapic_base_addr
extern ap_trampoline_bin
extern ap_trampoline_size

%include "build/ap_trampoline_offsets.h"


global start_aps
start_aps:
    mov rax, cpu_count
    mov [0x1000 + cpu_count_addr_OFFSET], rax
    mov rax, cpu_core
    mov [0x1000 + cpu_core_addr_OFFSET], rax
    mov rax, ap_started
    mov [0x1000 + ap_started_addr_OFFSET], rax

    mov rax, [gdt_descriptor]
    mov [0x1000 + gdt_descriptor_OFFSET], rax
    mov rax, [gdt_descriptor + 8]
    mov [0x1000 + gdt_descriptor_OFFSET + 8], rax

    mov rax, [idt_ptr]
    mov [0x1000 + idt_ptr_OFFSET], rax
    mov rax, [idt_ptr + 8]
    mov [0x1000 + idt_ptr_OFFSET + 8], rax

    mov rbx, 1
.start_ap_loop:
    cmp rbx, [cpu_count]
    jge .done

    mov rax, [ap_stacks + rbx * 8]
    mov [0x1000 + ap_stack_top_OFFSET], rax

    mov eax, 0x000C4500 ; INIT IPI all excluding self
    mov [lapic_base_addr + 0x310], eax

    call delay

    mov eax, 0x000C4600 | 0x01 ; STARTUP IPI to 0x1000
    mov [lapic_base_addr + 0x310], eax

    call wait_for_ap

    inc rbx
    jmp .start_ap_loop

.done:
    ret

delay:
    mov ecx, 0x10000
.delay_loop:
    pause
    loop .delay_loop
    ret

wait_for_ap:
    mov rcx, 1000000
.wait_loop:
    pause
    cmp byte [r15 + rbx], 1
    je .done
    loop .wait_loop
.done:
    ret