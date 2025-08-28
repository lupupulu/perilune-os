#ifndef _CPU_H_
#define _CPU_H_

#include "memory.h"

extern void gdt_init(void);
extern void tss_init(void);
extern void idt_init(void);
extern void enable_interrupts(void);
extern void disable_interrupts(void);
extern void enable_syscall(void);

typedef struct {
    uint64 r15;
    uint64 r14;
    uint64 r13;
    uint64 r12;
    uint64 r11;
    uint64 r10;
    uint64 r9;
    uint64 r8;
    uint64 rbp;
    uint64 rdi;
    uint64 rsi;
    uint64 rdx;
    uint64 rcx;
    uint64 rbx;
    uint64 rax;
    uint64 interrupt_number;
    uint64 error_code;
    uint64 rip;
    uint64 cs;
    uint64 rflags;
    uint64 rsp;
    uint64 ss;
}interrupt_frame;
void interrupt_handler(interrupt_frame *stack);
void handle_exception(interrupt_frame *stack);
void irq_handler(interrupt_frame *stack);

#endif