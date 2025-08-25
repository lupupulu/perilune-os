#include <efi.h>
#include "cpu.h"
#include "memory.h"
#include "device.h"
#include "print.h"

void kmain(
    PERILUNE_MEMORY_DATA *MemoryData,
    PERILUNE_FRAME_BUFFER_INFO *FrameBufferInfo
){
    draw_init(FrameBufferInfo,200,200,640,400);

    parse_acpi_tables(MemoryData);
    enumerate_pci_devices((MCFG*)MemoryData->AcpiData.MCFG);

    draw_str(FrameBufferInfo,0,"ccccc");

    uint64 bufn=MemoryData->MemoryMapSize/MemoryData->DescriptorSize;
    memory_descriptor buf[bufn];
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