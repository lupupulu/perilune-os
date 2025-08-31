#ifndef _DEVICE_H_
#define _DEVICE_H_

#include <efi.h>
#include "memory.h"

#include <linux/input.h>

#pragma pack(push,1)

typedef struct {
    char signature[4];
    uint32 length;
    uint8 revision;
    uint8 checksum;
    char oem_id[6];
    char oem_table_id[8];
    uint32 oem_revision;
    uint32 creator_id;
    uint32 creator_revision;
}ACPI_SDT_HEADER;

typedef struct {
    char signature[8];
    uint8 checksum;
    char oem_id[6];
    uint8 revision;
    uint32 rsdt_address;
}RSDP;

typedef struct {
    RSDP v1;
    uint32 length;
    uint64 xsdt_address;
    uint8 extended_checksum;
    uint8 reserved[3];
}RSDP20;

typedef struct {
    ACPI_SDT_HEADER header;
    uint32 firmware_ctrl;
    uint32 dsdt;
    uint8 reserved;
    uint8 preferred_pm_profile;
    uint16 sci_int;
    uint32 smi_cmd;
    uint8 acpi_enable;
    uint8 acpi_disable;
    // ...
}FADT;

typedef struct {
    ACPI_SDT_HEADER header;
    uint32 lapic_address;
    uint32 flags;
    // ...
}MADT;

typedef struct {
    uint8 type;
    uint8 length;
}MADT_ENTRY_HEADER;

typedef struct {
    MADT_ENTRY_HEADER header;
    uint8 acpi_processor_id;
    uint8 apic_id;
    uint32 flags;
}MADT_PROCESSOR_LOCAL_APIC;

typedef struct {
    MADT_ENTRY_HEADER header;
    uint8 io_apic_id;
    uint8 reserved;
    uint32 io_apic_address;
    uint32 global_system_interrupt_base;
}MADT_IO_APIC;

typedef struct {
    MADT_ENTRY_HEADER header;
    uint8 bus;
    uint8 source;
    uint32 interrupt;
    uint16 flags;
}MADT_INTERRUPT_SOURCE_OVERRIDE;

typedef struct {
    MADT_ENTRY_HEADER header;
    uint16 flags;
    uint32 local_apic_address;
}MADT_LOCAL_APIC_ADDRESS_OVERRIDE;

typedef struct {
    ACPI_SDT_HEADER header;
    uint64 reserved;
}MCFG;

typedef struct {
    uint64 base_address;
    uint16 segment_group;
    uint8 start_bus;
    uint8 end_bus;
    uint32 reserved;
}MCFG_ENTRY;

#pragma pack(pop)


typedef struct {
    uint8 acpi_processor_id;
    uint8 apic_id;
    uint32 flags;
}cpu_core_info;
void parse_acpi_tables(PERILUNE_MEMORY_DATA *memory_data);

void parse_madt_entires(MADT *madt);

extern unsigned char ap_trampoline_bin[];
extern unsigned long ap_trampoline_size;
int init_ap_stacks(uint64 size);

void parse_mcfg_entires(MCFG *mcfg);


typedef struct {
    uint32 clb;     // Command List Base Address
    uint32 clbu;    // Command List Base Address Upper 32 Bits
    uint32 fb;      // FIS Base Address
    uint32 fbu;     // FIS Base Address Upper 32 Bits
    uint32 is;      // Interrupt Status
    uint32 ie;      // Interrupt Enable
    uint32 cmd;     // Command and Status
    uint32 rsv0;    // Reserved
    uint32 tfd;     // Task File Data
    uint32 sig;     // Signature
    uint32 ssts;    // SATA Status
    uint32 sctl;    // SATA Control
    uint32 serr;    // SATA Error
    uint32 sact;    // SATA Active
    uint32 ci;      // Command Issue
    uint32 sntf;    // SATA Notification
    uint32 fbs;     // FIS-Based Switch Control
    uint32 rsv1[11];// Reserved
    uint32 vendor[4];// Vendor Specific
}HBA_PORT;

typedef struct {
    uint32 cap;     // Host Capability
    uint32 ghc;     // Global Host Control
    uint32 is;      // Interrupt Status
    uint32 pi;      // Ports Implemented
    uint32 vs;      // Version
    uint32 ccc_ctl; // Command Completion Coalescing Control
    uint32 ccc_pts; // Command Completion Coalescing Ports
    uint32 em_loc;  // Enclosure Management Location
    uint32 em_ctl;  // Enclosure Management Control
    uint32 cap2;    // Host Capability Extended
    uint32 bohc;    // BIOS/OS Handoff Control and Status
    uint8 rsv[0xA0-0x2C]; // Reserved
    uint8 vendor[0x100-0xA0]; // Vendor Specific
    HBA_PORT ports[32]; // 1~32
}HBA_MEM;

#define FIS_TYPE_REG_H2D    0x27
#define FIS_TYPE_REG_D2H    0x34
#define FIS_TYPE_DMA_ACT    0x39
#define FIS_TYPE_DMA_SETUP  0x41
#define FIS_TYPE_DATA       0x46
#define FIS_TYPE_BIST       0x58
#define FIS_TYPE_PIO_SETUP  0x5F
#define FIS_TYPE_DEV_BITS   0xA1

typedef struct {
    uint8 cfl:5;    // Command FIS Length in DWORDS
    uint8 a:1;      // ATAPI
    uint8 w:1;      // Write
    uint8 p:1;      // Prefetchable

    uint8 r:1;      // Reset
    uint8 b:1;      // BIST
    uint8 c:1;      // Clear Busy upon R_OK
    uint8 rsv0:1;   // Reserved
    uint8 pmp:4;    // Port Multiplier Port

    uint16 prdtl;   // Physical Region Descriptor Table Length

    volatile uint32 prdbc;  // Physical Region Descriptor Byte Count

    uint32 ctba;    // Command Table Base Address
    uint32 ctbau;   // Command Table Base Address Upper

    uint32 rsv1[4]; // Reserved
}HBA_CMD_HEADER;

typedef struct {
    uint8 cfis[64];     // Command FIS
    uint8 acmd[16];     // ATAPI Command
    uint8 rsv[48];      // Reserved

    // PRDT
    struct {
        uint32 dba;     // Data Base Address
        uint32 dbau;    // Data Base Address Upper
        uint32 rsv;     // Reserved
        uint32 dbc:22;  // Data Byte Count
        uint32 rsv2:9;  // Reserved
        uint32 i:1;     // Interrupt on Completion
    } prdt_entry[65535]; // Physical Region Descriptor Table
}HBA_CMD_TABLE;

typedef struct {
    uint8 dsfis[28];    // DMA Setup FIS
    uint8 pad0[4];      // Padding

    uint8 psfis[20];    // PIO Setup FIS
    uint8 pad1[12];     // Padding

    uint8 rfis[20];     // Register - Device to Host FIS
    uint8 pad2[4];      // Padding

    uint8 sdbfis[8];    // Set Device Bits FIS
    uint8 ufis[64];     // Unknown FIS
    uint8 rsv[96];      // Reserved
}HBA_RECV_FIS;
// uint8 acpi_checksum(void *data,uint64 length);

#endif