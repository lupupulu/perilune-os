#include <efi.h>
#include "cpu.h"
#include "memory.h"
#include "device.h"
#include "print.h"

void kmain(
    PERILUNE_MEMORY_DATA *MemoryData,
    PERILUNE_FRAME_BUFFER_INFO *FrameBufferInfo
){
    // gdt_init();
    // tss_init();
    // idt_init();
    // enable_interrupts();

    memory_descriptor_init(MemoryData);

    // draw_init(FrameBufferInfo,200,200,640,400);

    parse_acpi_tables(MemoryData);

    parse_madt_entires((MADT*)MemoryData->AcpiData.MADT);
    kmemcpy((void*)0x1000,ap_trampoline_bin,ap_trampoline_size);
    if(init_ap_stacks(8192)==0){
        start_aps();
    }

    parse_mcfg_entires((MCFG*)MemoryData->AcpiData.MCFG);


    // draw_str(FrameBufferInfo,0,"ccccc");

    while(1){
        __asm__("hlt");
    }
    return ;
}