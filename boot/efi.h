#ifndef PERILUNE_EFI_H
#define PERILUNE_EFI_H

// Directional parameter macros
#define IN
#define OUT
#define OPTIONAL
#define CONST const

// Base type definitions
typedef unsigned char      BOOLEAN;
typedef signed   long long INTN;
typedef unsigned long long UINTN;
typedef signed   char      INT8;
typedef unsigned char      UINT8;
typedef signed   short     INT16;
typedef unsigned short     UINT16;
typedef signed   int       INT32;
typedef unsigned int       UINT32;
typedef signed   long long INT64;
typedef unsigned long long UINT64;
typedef unsigned char      CHAR8;
typedef unsigned short     CHAR16;
typedef void               VOID;

// GUID structure definition
typedef struct {
    UINT32 Data1;
    UINT16 Data2;
    UINT16 Data3;
    UINT8  Data4[8];
} EFI_GUID;

// Handle and status types
typedef UINTN  EFI_STATUS;
typedef VOID*  EFI_HANDLE;
typedef VOID*  EFI_EVENT;
typedef UINT64 EFI_LBA;
typedef UINTN  EFI_TPL;

#define EFI_SUCCESS 0
#define EFI_ERROR_MASK            0x8000000000000000
#define EFI_LOAD_ERROR            (1  | EFI_ERROR_MASK)
#define EFI_INVALID_PARAMETER     (2  | EFI_ERROR_MASK)
#define EFI_UNSUPPORTED           (3  | EFI_ERROR_MASK)
#define EFI_BAD_BUFFER_SIZE       (4  | EFI_ERROR_MASK)
#define EFI_BUFFER_TOO_SMALL      (5  | EFI_ERROR_MASK)
#define EFI_NOT_READY             (6  | EFI_ERROR_MASK)
#define EFI_DEVICE_ERROR          (7  | EFI_ERROR_MASK)
#define EFI_WRITE_PROTECTED       (8  | EFI_ERROR_MASK)
#define EFI_OUT_OF_RESOURCES      (9  | EFI_ERROR_MASK)
#define EFI_NOT_FOUND             (14 | EFI_ERROR_MASK)
#define EFI_ACCESS_DENIED         (15 | EFI_ERROR_MASK)
#define EFI_ERROR(Status) ((INTN)(Status) < 0)

// Network address types
typedef struct {UINT8 Addr[32];} EFI_MAC_ADDRESS;
typedef struct {UINT8 Addr[4];}  EFI_IPv4_ADDRESS;
typedef struct {UINT8 Addr[16];} EFI_IPv6_ADDRESS;
typedef struct {UINT32 Addr[4];} EFI_IP_ADDRESS;

// Common table header
typedef struct {
    UINT64 Signature;
    UINT32 Revision;
    UINT32 HeaderSize;
    UINT32 CRC32;
    UINT32 Reserved;
} EFI_TABLE_HEADER;

// Memory type enumeration
typedef enum {
    EfiReservedMemoryType,
    EfiLoaderCode,
    EfiLoaderData,
    EfiBootServicesCode,
    EfiBootServicesData,
    EfiRuntimeServicesCode,
    EfiRuntimeServicesData,
    EfiConventionalMemory,
    EfiUnusableMemory,
    EfiACPIReclaimMemory,
    EfiACPIMemoryNVS,
    EfiMemoryMappedIO,
    EfiMemoryMappedIOPortSpace,
    EfiPalCode,
    EfiPersistentMemory,
    EfiMaxMemoryType
} EFI_MEMORY_TYPE;

// Address type definitions
typedef UINT64 EFI_PHYSICAL_ADDRESS;
typedef UINT64 EFI_VIRTUAL_ADDRESS;

// Time structure definitions
typedef struct {
    UINT16 Year;
    UINT8  Month;
    UINT8  Day;
    UINT8  Hour;
    UINT8  Minute;
    UINT8  Second;
    UINT8  Pad1;
    UINT32 Nanosecond;
    INT16  TimeZone;
    UINT8  Daylight;
    UINT8  Pad2;
} EFI_TIME;

typedef struct EFI_SYSTEM_TABLE EFI_SYSTEM_TABLE;

typedef struct {
    UINT32  Resolution;
    UINT32  Accuracy;
    BOOLEAN SetsToZero;
} EFI_TIME_CAPABILITIES;

// Memory descriptor structure
typedef struct {
    UINT32                  Type;
    EFI_PHYSICAL_ADDRESS    PhysicalStart;
    EFI_VIRTUAL_ADDRESS     VirtualStart;
    UINT64                  NumberOfPages;
    UINT64                  Attribute;
} EFI_MEMORY_DESCRIPTOR;

// Event type definitions
#define EVT_TIMER                         0x80000000
#define EVT_RUNTIME                       0x40000000
#define EVT_NOTIFY_WAIT                   0x00000100
#define EVT_NOTIFY_SIGNAL                 0x00000200
#define EVT_SIGNAL_EXIT_BOOT_SERVICES     0x00000201
#define EVT_SIGNAL_VIRTUAL_ADDRESS_CHANGE 0x60000202

// Timer delay types
typedef enum {
    TimerCancel,
    TimerPeriodic,
    TimerRelative
} EFI_TIMER_DELAY;

// Memory allocation types
typedef enum {
    AllocateAnyPages,
    AllocateMaxAddress,
    AllocateAddress,
    MaxAllocateType
} EFI_ALLOCATE_TYPE;

// System reset types
typedef enum {
    EfiResetCold,
    EfiResetWarm,
    EfiResetShutdown,
    EfiResetPlatformSpecific
} EFI_RESET_TYPE;

// Handle search types
typedef enum {
    AllHandles,
    ByRegisterNotify,
    ByProtocol
} EFI_LOCATE_SEARCH_TYPE;

// Protocol information structure
typedef struct {
    EFI_HANDLE AgentHandle;
    EFI_HANDLE ControllerHandle;
    UINT32     Attributes;
    UINT32     OpenCount;
} EFI_OPEN_PROTOCOL_INFORMATION_ENTRY;

// Event notification function type
typedef VOID (*EFI_EVENT_NOTIFY)(EFI_EVENT Event, VOID *Context);

// Interface type declaration
typedef UINTN EFI_INTERFACE_TYPE;

// Forward declarations
typedef struct EFI_DEVICE_PATH_PROTOCOL EFI_DEVICE_PATH_PROTOCOL;
typedef struct EFI_CAPSULE_HEADER EFI_CAPSULE_HEADER;

// Input key structure
struct EFI_INPUT_KEY {
    UINT16 ScanCode;
    CHAR16 UnicodeChar;
};

// Text input protocol
typedef struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL {
    EFI_STATUS (*Reset)(IN struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This, IN BOOLEAN ExtendedVerification);
    EFI_STATUS (*ReadKeyStroke)(IN struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This, OUT struct EFI_INPUT_KEY *Key);
    EFI_STATUS (*WaitForEvent)(IN UINT64 NumberOfEvents, OUT VOID **Event, OUT UINT64 *Index);
} EFI_SIMPLE_TEXT_INPUT_PROTOCOL;

// Text output protocol
typedef struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
    UINT64 _buf;
    EFI_STATUS (*OutputString)(IN struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This, IN CHAR16 *String);
    UINT64 _buf2[4];
    EFI_STATUS (*ClearScreen)(IN struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This);
} EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;

// Runtime services table
typedef struct EFI_RUNTIME_SERVICES {
    EFI_TABLE_HEADER Hdr;
    
    // Time services
    EFI_STATUS (*GetTime)(OUT EFI_TIME *Time, OPTIONAL OUT EFI_TIME_CAPABILITIES *Capabilities);
    EFI_STATUS (*SetTime)(IN EFI_TIME *Time);
    EFI_STATUS (*GetWakeupTime)(OUT BOOLEAN *Enabled, OUT BOOLEAN *Pending, OUT EFI_TIME *Time);
    EFI_STATUS (*SetWakeupTime)(IN BOOLEAN Enable, OPTIONAL IN EFI_TIME *Time);
    
    // Virtual memory services
    EFI_STATUS (*SetVirtualAddressMap)(IN UINTN MemoryMapSize, IN UINTN DescriptorSize, IN UINT32 DescriptorVersion, IN EFI_MEMORY_DESCRIPTOR *VirtualMap);
    EFI_STATUS (*ConvertPointer)(IN UINTN DebugDisposition, IN OUT VOID **Address);
    
    // Variable services
    EFI_STATUS (*GetVariable)(IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid, OPTIONAL OUT UINT32 *Attributes, IN OUT UINTN *DataSize, OUT VOID *Data);
    EFI_STATUS (*GetNextVariableName)(IN OUT UINTN *VariableNameSize, IN OUT CHAR16 *VariableName, IN OUT EFI_GUID *VendorGuid);
    EFI_STATUS (*SetVariable)(IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid, IN UINT32 Attributes, IN UINTN DataSize, IN VOID *Data);
    
    // Miscellaneous services
    EFI_STATUS (*GetNextHighMonotonicCount)(OUT UINT32 *HighCount);
    EFI_STATUS (*ResetSystem)(IN EFI_RESET_TYPE ResetType, IN EFI_STATUS ResetStatus, IN UINTN DataSize, OPTIONAL IN VOID *ResetData);
    
    // Capsule services
    EFI_STATUS (*UpdateCapsule)(IN EFI_CAPSULE_HEADER **CapsuleHeaderArray, IN UINTN CapsuleCount, IN EFI_PHYSICAL_ADDRESS ScatterGatherList);
    EFI_STATUS (*QueryCapsuleCapabilities)(IN EFI_CAPSULE_HEADER **CapsuleHeaderArray, IN UINTN CapsuleCount, OUT UINT64 *MaximumCapsuleSize, OUT EFI_RESET_TYPE *ResetType);
    
    // Variable information service
    EFI_STATUS (*QueryVariableInfo)(IN UINT32 Attributes, OUT UINT64 *MaximumVariableStorageSize, OUT UINT64 *RemainingVariableStorageSize, OUT UINT64 *MaximumVariableSize);
} EFI_RUNTIME_SERVICES;

// Boot services table
typedef struct EFI_BOOT_SERVICES {
    EFI_TABLE_HEADER Hdr;
    
    // Task priority services
    EFI_TPL (*RaiseTPL)(IN EFI_TPL NewTpl);
    VOID (*RestoreTPL)(IN EFI_TPL OldTpl);
    
    // Memory management services
    EFI_STATUS (*AllocatePages)(IN EFI_ALLOCATE_TYPE Type, IN EFI_MEMORY_TYPE MemoryType, IN UINTN Pages, OUT EFI_PHYSICAL_ADDRESS *Memory);
    EFI_STATUS (*FreePages)(IN EFI_PHYSICAL_ADDRESS Memory, IN UINTN Pages);
    EFI_STATUS (*GetMemoryMap)(IN OUT UINTN *MemoryMapSize, OUT EFI_MEMORY_DESCRIPTOR *MemoryMap, OUT UINTN *MapKey, OUT UINTN *DescriptorSize, OUT UINT32 *DescriptorVersion);
    EFI_STATUS (*AllocatePool)(IN EFI_MEMORY_TYPE PoolType, IN UINTN Size, OUT VOID **Buffer);
    EFI_STATUS (*FreePool)(IN VOID *Buffer);
    
    // Event services
    EFI_STATUS (*CreateEvent)(IN UINT32 Type, IN EFI_TPL NotifyTpl, IN EFI_EVENT_NOTIFY NotifyFunction, IN OPTIONAL VOID *NotifyContext, OUT EFI_EVENT *Event);
    EFI_STATUS (*SetTimer)(IN EFI_EVENT Event, IN EFI_TIMER_DELAY Type, IN UINT64 TriggerTime);
    EFI_STATUS (*WaitForEvent)(IN UINTN NumberOfEvents, IN EFI_EVENT *Event, OUT UINTN *Index);
    EFI_STATUS (*SignalEvent)(IN EFI_EVENT Event);
    EFI_STATUS (*CloseEvent)(IN EFI_EVENT Event);
    EFI_STATUS (*CheckEvent)(IN EFI_EVENT Event);
    
    // Protocol handler services
    EFI_STATUS (*InstallProtocolInterface)(IN OUT EFI_HANDLE *Handle, IN EFI_GUID *Protocol, IN EFI_INTERFACE_TYPE InterfaceType, IN VOID *Interface);
    EFI_STATUS (*ReinstallProtocolInterface)(IN EFI_HANDLE Handle, IN EFI_GUID *Protocol, IN VOID *OldInterface, IN VOID *NewInterface);
    EFI_STATUS (*UninstallProtocolInterface)(IN EFI_HANDLE Handle, IN EFI_GUID *Protocol, IN VOID *Interface);
    EFI_STATUS (*HandleProtocol)(IN EFI_HANDLE Handle, IN EFI_GUID *Protocol, OUT VOID **Interface);
    VOID *Reserved;
    EFI_STATUS (*RegisterProtocolNotify)(IN EFI_GUID *Protocol, IN EFI_EVENT Event, OUT VOID **Registration);
    EFI_STATUS (*LocateHandle)(IN EFI_LOCATE_SEARCH_TYPE SearchType, IN OPTIONAL EFI_GUID *Protocol, IN OPTIONAL VOID *SearchKey, IN OUT UINTN *BufferSize, OUT EFI_HANDLE *Buffer);
    EFI_STATUS (*LocateDevicePath)(IN EFI_GUID *Protocol, IN OUT EFI_DEVICE_PATH_PROTOCOL **DevicePath, OUT EFI_HANDLE *Device);
    EFI_STATUS (*InstallConfigurationTable)(IN EFI_GUID *Guid, IN VOID *Table);
    
    // Image services
    EFI_STATUS (*LoadImage)(IN BOOLEAN BootPolicy, IN EFI_HANDLE ParentImageHandle, IN EFI_DEVICE_PATH_PROTOCOL *DevicePath, IN OPTIONAL VOID *SourceBuffer, IN UINTN SourceSize, OUT EFI_HANDLE *ImageHandle);
    EFI_STATUS (*StartImage)(IN EFI_HANDLE ImageHandle, OUT OPTIONAL UINTN *ExitDataSize, OUT OPTIONAL CHAR16 **ExitData);
    EFI_STATUS (*Exit)(IN EFI_HANDLE ImageHandle, IN EFI_STATUS ExitStatus, IN UINTN ExitDataSize, IN OPTIONAL CHAR16 *ExitData);
    EFI_STATUS (*UnloadImage)(IN EFI_HANDLE ImageHandle);
    
    // Miscellaneous services
    EFI_STATUS (*ExitBootServices)(IN EFI_HANDLE ImageHandle, IN UINTN MapKey);
    EFI_STATUS (*GetNextMonotonicCount)(OUT UINT64 *Count);
    EFI_STATUS (*Stall)(IN UINTN Microseconds);
    EFI_STATUS (*SetWatchdogTimer)(IN UINTN Timeout, IN UINT64 WatchdogCode, IN UINTN DataSize, IN OPTIONAL CHAR16 *WatchdogData);
    
    // Controller services
    EFI_STATUS (*ConnectController)(IN EFI_HANDLE ControllerHandle, IN OPTIONAL EFI_HANDLE *DriverImageHandle, IN OPTIONAL EFI_DEVICE_PATH_PROTOCOL *RemainingDevicePath, IN BOOLEAN Recursive);
    EFI_STATUS (*DisconnectController)(IN EFI_HANDLE ControllerHandle, IN OPTIONAL EFI_HANDLE DriverImageHandle, IN OPTIONAL EFI_HANDLE ChildHandle);
    
    // Protocol open/close services
    EFI_STATUS (*OpenProtocol)(IN EFI_HANDLE Handle, IN EFI_GUID *Protocol, OUT VOID **Interface, IN EFI_HANDLE AgentHandle, IN EFI_HANDLE ControllerHandle, IN UINT32 Attributes);
    EFI_STATUS (*CloseProtocol)(IN EFI_HANDLE Handle, IN EFI_GUID *Protocol, IN EFI_HANDLE AgentHandle, IN EFI_HANDLE ControllerHandle);
    EFI_STATUS (*OpenProtocolInformation)(IN EFI_HANDLE Handle, IN EFI_GUID *Protocol, OUT EFI_OPEN_PROTOCOL_INFORMATION_ENTRY **EntryBuffer, OUT UINTN *EntryCount);
    
    // Protocol information services
    EFI_STATUS (*ProtocolsPerHandle)(IN EFI_HANDLE Handle, OUT EFI_GUID ***ProtocolBuffer, OUT UINTN *ProtocolBufferCount);
    EFI_STATUS (*LocateHandleBuffer)(IN EFI_LOCATE_SEARCH_TYPE SearchType, IN OPTIONAL EFI_GUID *Protocol, IN OPTIONAL VOID *SearchKey, OUT UINTN *NoHandles, OUT EFI_HANDLE **Buffer);
    EFI_STATUS (*LocateProtocol)(IN EFI_GUID *Protocol, IN OPTIONAL VOID *Registration, OUT VOID **Interface);
    
    // Multiple protocol services
    EFI_STATUS (*InstallMultipleProtocolInterfaces)(IN OUT EFI_HANDLE *Handle, ...);
    EFI_STATUS (*UninstallMultipleProtocolInterfaces)(IN EFI_HANDLE Handle, ...);
    
    // CRC32 service
    EFI_STATUS (*CalculateCrc32)(IN VOID *Data, IN UINTN DataSize, OUT UINT32 *Crc32);
    
    // Memory operations
    VOID (*CopyMem)(OUT VOID *Destination, IN VOID *Source, IN UINTN Length);
    VOID (*SetMem)(OUT VOID *Buffer, IN UINTN Size, IN UINT8 Value);
    
    // Extended event service
    EFI_STATUS (*CreateEventEx)(IN UINT32 Type, IN EFI_TPL NotifyTpl, IN EFI_EVENT_NOTIFY NotifyFunction, IN OPTIONAL VOID *NotifyContext, IN CONST EFI_GUID *EventGroup, OUT EFI_EVENT *Event);
} EFI_BOOT_SERVICES;

// Loaded Image Protocol GUID
#define EFI_LOADED_IMAGE_PROTOCOL_GUID {0x5B1B31A1,0x9562,0x11d2,{0x8E,0x3F,0x00,0xA0,0xC9,0x69,0x72,0x3B}}

// Loaded Image Protocol structure
typedef struct EFI_LOADED_IMAGE_PROTOCOL {
    UINT32 Revision;
    EFI_HANDLE ParentHandle;
    EFI_SYSTEM_TABLE *SystemTable;
    EFI_HANDLE DeviceHandle;
    EFI_DEVICE_PATH_PROTOCOL *FilePath;
    VOID *Reserved;
    UINT32 LoadOptionsSize;
    VOID *LoadOptions;
    VOID *ImageBase;
    UINT64 ImageSize;
    EFI_MEMORY_TYPE ImageCodeType;
    EFI_MEMORY_TYPE ImageDataType;
    EFI_STATUS (*Unload)(IN EFI_HANDLE ImageHandle);
} EFI_LOADED_IMAGE_PROTOCOL;

// File System Protocol GUID
#define EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID {0x0964e5b22,0x6459,0x11d2,{0x8e,0x39,0x00,0xa0,0xc9,0x69,0x72,0x3b}}

// File Protocol structure
typedef struct EFI_FILE_PROTOCOL {
    UINT64 Revision;
    EFI_STATUS (*Open)(IN struct EFI_FILE_PROTOCOL *This, OUT struct EFI_FILE_PROTOCOL **NewHandle, IN CHAR16 *FileName, IN UINT64 OpenMode, IN UINT64 Attributes);
    EFI_STATUS (*Close)(IN struct EFI_FILE_PROTOCOL *This);
    EFI_STATUS (*Delete)(IN struct EFI_FILE_PROTOCOL *This);
    EFI_STATUS (*Read)(IN struct EFI_FILE_PROTOCOL *This, IN OUT UINTN *BufferSize, OUT VOID *Buffer);
    EFI_STATUS (*Write)(IN struct EFI_FILE_PROTOCOL *This, IN OUT UINTN *BufferSize, IN VOID *Buffer);
    EFI_STATUS (*GetPosition)(IN struct EFI_FILE_PROTOCOL *This, OUT UINT64 *Position);
    EFI_STATUS (*SetPosition)(IN struct EFI_FILE_PROTOCOL *This, IN UINT64 Position);
    EFI_STATUS (*GetInfo)(IN struct EFI_FILE_PROTOCOL *This, IN EFI_GUID *InformationType, IN OUT UINTN *BufferSize, OUT VOID *Buffer);
    EFI_STATUS (*SetInfo)(IN struct EFI_FILE_PROTOCOL *This, IN EFI_GUID *InformationType, IN UINTN BufferSize, IN VOID *Buffer);
    EFI_STATUS (*Flush)(IN struct EFI_FILE_PROTOCOL *This);
} EFI_FILE_PROTOCOL;

// File OpenMode
#define EFI_FILE_MODE_READ   0x0000000000000001
#define EFI_FILE_MODE_WRITE  0x0000000000000002
#define EFI_FILE_MODE_CREATE 0x8000000000000000

// File Attributes
#define EFI_FILE_READ_ONLY  0x0000000000000001
#define EFI_FILE_HIDDEN     0x0000000000000002
#define EFI_FILE_SYSTEM     0x0000000000000004
#define EFI_FILE_DIRECTORY  0x0000000000000010
#define EFI_FILE_ARCHIVE    0x0000000000000020

// File Info GUID
#define EFI_FILE_INFO_GUID {0x09576e92,0x6d3f,0x11d2,{0x8e,0x39,0x00,0xa0,0xc9,0x69,0x72,0x3b}}

// File information structure
typedef struct {
    UINT64      Size;
    UINT64      FileSize;
    UINT64      PhysicalSize;
    EFI_TIME    CreateTime;
    EFI_TIME    LastAccessTime;
    EFI_TIME    ModificationTime;
    UINT64      Attribute;
    CHAR16      FileName[1];
} EFI_FILE_INFO;

// File System Protocol structure
typedef struct EFI_SIMPLE_FILE_SYSTEM_PROTOCOL {
    UINT64 Revision;
    EFI_STATUS (*OpenVolume)(IN struct EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *This, OUT EFI_FILE_PROTOCOL **Root);
} EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;

// Pixel format definitions
typedef enum {
    PixelRedGreenBlueReserved8BitPerColor,
    PixelBlueGreenRedReserved8BitPerColor,
    PixelBitMask,
    PixelBltOnly,
    PixelFormatMax
} EFI_GRAPHICS_PIXEL_FORMAT;

// Pixel bitmask structure
typedef struct {
    UINT32 RedMask;
    UINT32 GreenMask;
    UINT32 BlueMask;
    UINT32 ReservedMask;
} EFI_PIXEL_BITMASK;

// BLT pixel structure
typedef struct {
    UINT8 Blue;
    UINT8 Green;
    UINT8 Red;
    UINT8 Reserved;
} EFI_GRAPHICS_OUTPUT_BLT_PIXEL;

// Graphics mode information
typedef struct {
    UINT32 Version;
    UINT32 HorizontalResolution;
    UINT32 VerticalResolution;
    EFI_GRAPHICS_PIXEL_FORMAT PixelFormat;
    EFI_PIXEL_BITMASK PixelInformation;
    UINT32 PixelsPerScanLine;
} EFI_GRAPHICS_OUTPUT_MODE_INFORMATION;

// Graphics protocol mode structure
typedef struct {
    UINT32 MaxMode;
    UINT32 Mode;
    EFI_GRAPHICS_OUTPUT_MODE_INFORMATION *Info;
    UINTN SizeOfInfo;
    EFI_PHYSICAL_ADDRESS FrameBufferBase;
    UINTN FrameBufferSize;
} EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE;

// BLT operation types
typedef enum {
    EfiBltVideoFill,
    EfiBltVideoToBltBuffer,
    EfiBltBufferToVideo,
    EfiBltVideoToVideo,
    EfiGraphicsOutputBltOperationMax
} EFI_GRAPHICS_OUTPUT_BLT_OPERATION;

// Graphics Output Protocol GUID
#define EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID {0x9042a9de,0x23dc,0x4a38,{0x96,0xfb,0x7a,0xde,0xd0,0x80,0x51,0x6a}}

// Graphics Output Protocol structure
typedef struct EFI_GRAPHICS_OUTPUT_PROTOCOL {
    EFI_STATUS (*QueryMode)(IN struct EFI_GRAPHICS_OUTPUT_PROTOCOL *This, IN UINT32 ModeNumber, OUT UINTN *SizeOfInfo, OUT EFI_GRAPHICS_OUTPUT_MODE_INFORMATION **Info);
    EFI_STATUS (*SetMode)(IN struct EFI_GRAPHICS_OUTPUT_PROTOCOL *This, IN UINT32 ModeNumber);
    EFI_STATUS (*Blt)(IN struct EFI_GRAPHICS_OUTPUT_PROTOCOL *This, IN OUT EFI_GRAPHICS_OUTPUT_BLT_PIXEL *BltBuffer, IN EFI_GRAPHICS_OUTPUT_BLT_OPERATION BltOperation, IN UINTN SourceX, IN UINTN SourceY, IN UINTN DestinationX, IN UINTN DestinationY, IN UINTN Width, IN UINTN Height, IN UINTN Delta);
    EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE *Mode;
} EFI_GRAPHICS_OUTPUT_PROTOCOL;

// Configuration table entry
typedef struct EFI_CONFIGURATION_TABLE {
    EFI_GUID VendorGuid;
    VOID *VendorTable;
} EFI_CONFIGURATION_TABLE;

#define EFI_ACPI_20_TABLE_GUID {0x8868e871,0xe4f1,0x11d3,{0xbc,0x22,0x00,0x80,0xc7,0x3c,0x88,0x81}}
#define ACPI_TABLE_GUID {0xeb9d2d30,0x2d88,0x11d3,{0x9a,0x16,0x00,0x90,0x27,0x3f,0xc1,0x4d}}

// System table version constants
#define EFI_SYSTEM_TABLE_SIGNATURE 0x5453595320494249
#define EFI_2_70_SYSTEM_TABLE_REVISION ((2<<16)|(70))
#define EFI_2_60_SYSTEM_TABLE_REVISION ((2<<16)|(60))
#define EFI_2_50_SYSTEM_TABLE_REVISION ((2<<16)|(50))
#define EFI_2_40_SYSTEM_TABLE_REVISION ((2<<16)|(40))
#define EFI_2_31_SYSTEM_TABLE_REVISION ((2<<16)|(31))
#define EFI_2_30_SYSTEM_TABLE_REVISION ((2<<16)|(30))
#define EFI_2_20_SYSTEM_TABLE_REVISION ((2<<16)|(20))
#define EFI_2_10_SYSTEM_TABLE_REVISION ((2<<16)|(10))
#define EFI_2_00_SYSTEM_TABLE_REVISION ((2<<16)|(00))
#define EFI_1_10_SYSTEM_TABLE_REVISION ((1<<16)|(10))
#define EFI_1_02_SYSTEM_TABLE_REVISION ((1<<16)|(02))
#define EFI_SPECIFICATION_VERSION EFI_SYSTEM_TABLE_REVISION
#define EFI_SYSTEM_TABLE_REVISION EFI_2_70_SYSTEM_TABLE_REVISION

// System table structure
typedef struct EFI_SYSTEM_TABLE {
    EFI_TABLE_HEADER Hdr;
    CHAR16 *FirmwareVendor;
    UINT32 FirmwareRevision;
    EFI_HANDLE ConsoleInHandle;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL *ConIn;
    EFI_HANDLE ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut;
    EFI_HANDLE StandardErrorHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *StdErr;
    EFI_RUNTIME_SERVICES *RuntimeServices;
    EFI_BOOT_SERVICES *BootServices;
    UINTN NumberOfTableEntries;
    EFI_CONFIGURATION_TABLE *ConfigurationTable;
} EFI_SYSTEM_TABLE;


//Perilune part

typedef struct PERILUNE_ACPI_DATA{
    EFI_PHYSICAL_ADDRESS RSDP;
    EFI_PHYSICAL_ADDRESS XSDT;
    EFI_PHYSICAL_ADDRESS FADT;
    EFI_PHYSICAL_ADDRESS MADT;
    EFI_PHYSICAL_ADDRESS MCFG;
} PERILUNE_ACPI_DATA;

typedef struct PERILUNE_MEMORY_DATA{
    UINTN MemoryMapSize;
    UINTN DescriptorSize;
    UINT32 DescriptorVersion;
    EFI_MEMORY_DESCRIPTOR *MemoryMap;
    PERILUNE_ACPI_DATA AcpiData;
}PERILUNE_MEMORY_DATA;

typedef struct {
    UINT64 FrameBufferBase;
    UINT64 FrameBufferSize;
    UINT32 HorizontalResolution;
    UINT32 VerticalResolution;
    UINT32 PixelsPerScanLine;
    EFI_GRAPHICS_PIXEL_FORMAT PixelFormat;
}PERILUNE_FRAME_BUFFER_INFO;

#endif