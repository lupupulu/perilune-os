#include "cpu.h"
#include "io.h"

inline static void send_eoi(uint8 irq){
    if(irq>=8){
        outb(0xA0,0x20);
    }
    outb(0x20,0x20);
}

static inline void handle_exception(interrupt_frame *stack){
    // kmemset(stack,0,sizeof(interrupt_frame));
}

static inline void irq_handler(interrupt_frame *stack){
    switch(stack->interrupt_number-32){
    case 0:
        break;
    case 1:
        uint8 scancode=inb(0x60);
        break;
    }
}

void interrupt_handler(interrupt_frame *stack){
    if(stack->interrupt_number<32){
        handle_exception(stack);
    }else if(stack->interrupt_number>=32&&stack->interrupt_number<48){
        irq_handler(stack);
        send_eoi(stack->interrupt_number-32);
    }else{
    }
}

void syscall_handler(interrupt_frame *stack){
}