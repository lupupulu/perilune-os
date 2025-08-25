#ifndef _CPU_H_
#define _CPU_H_

extern void gdt_init(void);
extern void tss_init(void);
extern void idt_init(void);
extern void enable_interrupts(void);
extern void disable_interrupts(void);
extern void enable_syscall(void);

#endif