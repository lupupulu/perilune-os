#include "device.h"
#include "memory.h"
#include "print.h"
#include "build/ap_trampoline.h"

#define ACPI_SIGNATURE_FADT 0x50434146  // 'FACP'
#define ACPI_SIGNATURE_APIC 0x43495041  // 'APIC'
#define ACPI_SIGNATURE_MCFG 0x4746434D  // 'MCFG'

void parse_acpi_tables(PERILUNE_MEMORY_DATA *MemoryData){
    EFI_PHYSICAL_ADDRESS rsdp_addr=MemoryData->AcpiData.RSDP;
    if(!rsdp_addr){
        return;
    }

    RSDP *rsdp=(RSDP*)rsdp_addr;

    if(kmemcmp(rsdp->signature,"RSD PTR ",8)!=0){
        return;
    }

    RSDP20 *rsdp2=NULL;
    uint64 root_table_addr=0;
    int use_xsdt=0;

    if(rsdp->revision>=2) {
        rsdp2=(RSDP20*)rsdp;
        root_table_addr=rsdp2->xsdt_address;
        use_xsdt=1;
    }else{
        root_table_addr=(uint64)rsdp->rsdt_address;
    }

    if(!root_table_addr){
        return;
    }

    ACPI_SDT_HEADER *sdt_header=(ACPI_SDT_HEADER*)root_table_addr;

    uint32 entry_count=
        (sdt_header->length-sizeof(ACPI_SDT_HEADER))/ 
        (use_xsdt?sizeof(uint64):sizeof(uint32))
    ;

    for(uint32 i=0;i<entry_count;i++){
        uint64 table_addr=0;

        if(use_xsdt){
            uint64 *entries=
                (uint64*)((char*)sdt_header+sizeof(ACPI_SDT_HEADER));
            table_addr=entries[i];
        }else{
            uint32 *entries=
                (uint32*)((char*)sdt_header+sizeof(ACPI_SDT_HEADER));
            table_addr=(uint64)entries[i];
        }

        if(!table_addr){
            continue;
        }

        ACPI_SDT_HEADER *table_header=(ACPI_SDT_HEADER*)table_addr;

        uint32 signature =*(uint32*)table_header->signature;

        switch(signature){
            case ACPI_SIGNATURE_FADT:
                MemoryData->AcpiData.FADT=table_addr;
                break;
            case ACPI_SIGNATURE_APIC:
                MemoryData->AcpiData.MADT=table_addr;
                break;
            case ACPI_SIGNATURE_MCFG:
                MemoryData->AcpiData.MCFG=table_addr;
                break;
        }
    }

    if(use_xsdt){
        MemoryData->AcpiData.XSDT=root_table_addr;
    }
}

#ifndef MAX_CPU_CORE_INFO
#define MAX_CPU_CORE_INFO 256
#endif
cpu_core_info cpu_core[MAX_CPU_CORE_INFO];
uint32 cpu_count=0;
uint32 lapic_base_addr=0;

void parse_madt_entires(MADT *madt){
    if(!madt||kmemcmp(madt->header.signature,"APIC",4)!=0){
        return;
    }

    uint32 madt_length=madt->header.length;
    uint8 *madt_end=(uint8*)madt+madt_length;
    uint8 *entry_ptr=(uint8*)madt+sizeof(MADT);

    cpu_count=0;

    while(entry_ptr<madt_end) {
        MADT_ENTRY_HEADER *entry=(MADT_ENTRY_HEADER*)entry_ptr;

        switch(entry->type){
        case 0: // Processor Local APIC
            if(cpu_count<MAX_CPU_CORE_INFO){
                MADT_PROCESSOR_LOCAL_APIC* lapic=
                    (MADT_PROCESSOR_LOCAL_APIC*)entry;
                if(lapic->flags&1){
                    cpu_core[cpu_count].acpi_processor_id=
                        lapic->acpi_processor_id;
                    cpu_core[cpu_count].apic_id=lapic->apic_id;
                    cpu_core[cpu_count].flags=lapic->flags;
                    cpu_count++;
                }
            }
            break;

        case 1: // I/O APIC
            break;

        case 2: // Interrupt Source Override
            break;

        case 4: // Non-maskable Interrupt (NMI)
            break;

        case 5: // Local APIC Address Override
            MADT_LOCAL_APIC_ADDRESS_OVERRIDE *override=
                (MADT_LOCAL_APIC_ADDRESS_OVERRIDE*)entry;
            lapic_base_addr=override->local_apic_address;
            break;
        }

        entry_ptr+=entry->length;
    }
}


volatile uint8 ap_started[MAX_CPU_CORE_INFO]={0};
void *ap_stacks[MAX_CPU_CORE_INFO];

int init_ap_stacks(uint64 size){
    for(uint32 i=1;i<cpu_count;i++){
        ap_stacks[i]=kmalloc(size);
        if(!ap_stacks[i]){
            return -1;
        }
        if(ap_stacks[i]){
            ap_stacks[i]+=size;
        }
    }

    return 0;
}


// static inline uint32 get_apic_id(void){
//     uint32 *lapic_base_addr=(void*)0x1000-sizeof(uint64)*2;
//     return *(volatile uint32*)(lapic_base_addr+0x20)>>24;
// }
// static inline void load_gdt(void){
//     __asm__("lgdt [gdt_descriptor]");
// }
// static inline void load_idt(void){
//     __asm__("lidt [idt_ptr]");
// }

// #include "cpu.h"
// void ap_init(void){
//     uint32 apic_id=get_apic_id();
//     uint32 cpu_index=0;
//     uint32 *cpu_count=(void*)0x1000-sizeof(uint64);
//     for(uint32 i=0;i<*cpu_count;i++){
//         if(cpu_core[i].apic_id==apic_id){
//             cpu_index=i;
//             break;
//         }
//     }
//     ap_started[cpu_index]=1;

//     load_gdt();
//     load_idt();
//     enable_interrupts();
    
//     while(1){
//         __asm__("hlt");
//     }
// }



#define PCI_VENDOR_ID_OFFSET   0x00
#define PCI_DEVICE_ID_OFFSET   0x02
#define PCI_COMMAND_OFFSET     0x04
#define PCI_STATUS_OFFSET      0x06
#define PCI_REVISION_ID_OFFSET 0x08
#define PCI_CLASS_CODE_OFFSET  0x09
#define PCI_HEADER_TYPE_OFFSET 0x0E
#define PCI_BIST_OFFSET        0x0F

#define PCI_HEADER_TYPE_DEVICE  0x00
#define PCI_HEADER_TYPE_BRIDGE  0x01
#define PCI_HEADER_TYPE_CARDBUS 0x02

inline static void *pci_read_config(
    uint64 base,
    uint8 bus,
    uint8 device,
    uint8 function,
    uint16 offset
){
    uint64 address=base;
    address+=(uint64)bus<<20;
    address+=(uint64)device<<15;
    address+=(uint64)function<<12;
    address+=offset;
    return (void*)address;
}

#define pci_read_config32(base,bus,device,function,offset) \
    *(uint32*)pci_read_config(base,bus,device,function,offset)

#define pci_read_config16(base,bus,device,function,offset) \
    *(uint16*)pci_read_config(base,bus,device,function,offset)

#define pci_read_config8(base,bus,device,function,offset) \
    *(uint8*)pci_read_config(base,bus,device,function,offset)

inline static int pci_device_exists(
    uint64 base,
    uint8 bus,
    uint8 device,
    uint8 function
){
    uint16 vendor_id=pci_read_config16(
        base,
        bus,
        device,function,
        PCI_VENDOR_ID_OFFSET
    );
    return vendor_id!=0xFFFF;
}

inline static void scan_pci_bus(uint64 base,uint8 bus){
    for(uint8 device=0;device<32;device++){
        for(uint8 function=0;function<8;function++){
            if(!pci_device_exists(base,bus,device,function)){
                if(function==0){
                    break;
                }
                continue;
            }

            char buf[16];
            uint16 vendor_id=pci_read_config16(
                base,
                bus,
                device,
                function,
                PCI_VENDOR_ID_OFFSET
            );
            uint16 device_id=pci_read_config16(
                base,
                bus,
                device,
                function,PCI_DEVICE_ID_OFFSET
            );
            uint8 header_type=pci_read_config8(
                base,
                bus,
                device,
                function,
                PCI_HEADER_TYPE_OFFSET
            );
            uint8 class_code=pci_read_config8(
                base,
                bus,
                device,
                function,
                PCI_CLASS_CODE_OFFSET
            );
            uint8 subclass=pci_read_config8(
                base,
                bus,
                device,
                function,
                PCI_CLASS_CODE_OFFSET+1
            );
            uint8 prog_if=pci_read_config8(
                base,
                bus,
                device,
                function,
                PCI_CLASS_CODE_OFFSET+2
            );
            if(class_code==0x01&&subclass==0x06&&prog_if==0x01){
                // kputnx(vendor_id,4);
                // kputc(':');
                // kputnx(device_id,4);
                // kputc(':');
                // kputnx(class_code,2);
                // kputc(':');
                // kputnx(subclass,2);
                // kputc(':');
                // kputnx(prog_if,2);
                // kputc('\n');
                // draw_buffer();
            }
            if((header_type&0x7F)==PCI_HEADER_TYPE_BRIDGE){
                uint8 secondary_bus=pci_read_config8(
                    base,
                    bus,
                    device,
                    function,
                    0x19
                );
                scan_pci_bus(base,secondary_bus);
            }
        }
    }
}

void parse_mcfg_entires(MCFG *mcfg){
    if(!mcfg){
        return ;
    }

    uint32 entry_count=
        (mcfg->header.length-sizeof(MCFG))/sizeof(MCFG_ENTRY);

    kputd(entry_count);
    kputc('\n');

    MCFG_ENTRY *entries=(MCFG_ENTRY*)((char*)mcfg+sizeof(MCFG));

    for(uint32 i=0;i<entry_count;i++){
        kputd((entries+i)->start_bus);
        kputc(' ');
        kputd((entries+i)->end_bus);
        kputc('\n');
        draw_buffer();
        for(uint16 bus=(entries+i)->start_bus;bus<=(entries+i)->end_bus;bus++){
            scan_pci_bus((entries+i)->base_address,bus);
        }
    }
}