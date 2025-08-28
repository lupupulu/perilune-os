#ifndef _IO_H_
#define _IO_H_

#include "memory.h"

static inline uint8 inb(uint16 port){
    uint8 value;
    __asm__("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void outb(uint16 port,uint8 value){
    __asm__("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint16 inw(uint16 port){
    uint16 value;
    __asm__("inw %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void outw(uint16 port,uint16 value){
    __asm__("outw %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint32 inl(uint16 port){
    uint32 value;
    __asm__("inl %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static inline void outl(uint16 port, uint32 value){
    __asm__("outl %0, %1" : : "a"(value), "Nd"(port));
}

#endif