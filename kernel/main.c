#include <efi.h>
#include "cpu.h"
#include "memory.h"

void kmain(
    PERILUNE_MEMORY_DATA *MemoryData,
    PERILUNE_FRAME_BUFFER_INFO *FrameBufferInfo
){
    uint64 bufn=MemoryData->MemoryMapSize/MemoryData->DescriptorSize;
    memory_descriptor buf[bufn+1];
    memory_descriptor_init(buf,MemoryData,&bufn);

    gdt_init();
    tss_init();
    idt_init();
    enable_interrupts();

    while(1){
        __asm__("hlt");
    }
    return ;
}