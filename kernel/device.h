#ifndef _DEVICE_H_
#define _DEVICE_H_

#include <efi.h>
#include "memory.h"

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

void parse_acpi_tables(PERILUNE_MEMORY_DATA *memory_data);

void enumerate_pci_devices(MCFG *mcfg);

// uint8 acpi_checksum(void *data,uint64 length);

#endif