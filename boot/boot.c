#include <efi.h>

// #define PRINT
#define NULL 0
#define MAX_RETRY_COUNT 5

#ifdef PRINT
#define Cout SystemTable->ConOut
#define _Cout Cout
#define SimpleCheck Cout->OutputString(Cout,L"Check;\n\r");
#define PrintD(v){\
    UINTN tv=(v),len=0;\
    CHAR16 buf[128];\
    while(tv)\
        len++,tv/=10;\
    int i=0;\
    tv=(v);\
    while(tv)\
        buf[len-1-i]=tv%10+'0',i++,tv/=10;\
    buf[i]='\0';\
    Cout->OutputString(Cout,buf);\
}
#define PrintString(str) Cout->OutputString(Cout,str);
#define _PrintString(str) PrintString(str)
#endif
#define BootService SystemTable->BootServices

EFI_STATUS ExitBootServicesAndStartKernel(
    EFI_SYSTEM_TABLE *SystemTable,
    EFI_HANDLE ImageHandle,
    VOID *KernelEntry,
    EFI_GRAPHICS_OUTPUT_PROTOCOL *GOP
);
EFI_STATUS LoadKernel(
    EFI_SYSTEM_TABLE *SystemTable,
    EFI_HANDLE DeviceHandle,
    CHAR16 *Filename,
    VOID **Buffer,
    UINTN *FileSize
);
EFI_STATUS ParseElfAndLoad(
    EFI_SYSTEM_TABLE *SystemTable,
    VOID *ElfData,
    VOID **EntryPoint
);
EFI_STATUS FindAcpiTables(
    EFI_SYSTEM_TABLE *SystemTable,
    PERILUNE_ACPI_DATA *AcpiData
);
INTN CompareGUID(
    const EFI_GUID *a,
    const EFI_GUID *b
);




unsigned long efi_main(
    void *ImageHandle __attribute__ ((unused)),
    struct EFI_SYSTEM_TABLE *SystemTable){
    EFI_STATUS Status;
    EFI_GRAPHICS_OUTPUT_PROTOCOL *GOP;
    EFI_LOADED_IMAGE_PROTOCOL *LoadedImage;
    VOID *KernelBuffer=NULL;
    UINTN KernelSize=0;

    EFI_GUID EfiLoadedImageProtocolGuid=EFI_LOADED_IMAGE_PROTOCOL_GUID;
    EFI_GUID EfiGraphicsOutputProtocolGuid=EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;

    #ifdef PRINT
        Cout->ClearScreen(Cout);
        Cout->OutputString(Cout,L"Perilune(0.0.1) is booting...\n\r");
    #endif
    
    SystemTable->BootServices->SetWatchdogTimer(0,0,0,NULL);
    
    Status=SystemTable->BootServices->HandleProtocol(
        ImageHandle,
        &EfiLoadedImageProtocolGuid,
        (VOID**)&LoadedImage
    );

    if(EFI_ERROR(Status)){
        #ifdef PRINT
            Cout->OutputString(Cout,L"Get ImageHandle failed.\n\r");
        #endif
        return Status;
    }

    CHAR16 KernelName[]={'k','e','r','n','e','l','.','e','l','f','\0'};
    Status=LoadKernel(
        SystemTable,
        LoadedImage->DeviceHandle,
        KernelName,&KernelBuffer,
        &KernelSize);
    if(EFI_ERROR(Status)){
        #ifdef PRINT
            Cout->OutputString(Cout,L"LoadKernel failed.\n\r");
        #endif
        return Status;
    }

    #ifdef PRINT
        Cout->OutputString(Cout,L"LoadKernel success.\n\r");
    #endif
    
    Status=SystemTable->BootServices->LocateProtocol(
        &EfiGraphicsOutputProtocolGuid,
        NULL,
        (VOID**)&GOP
    );
    if(!EFI_ERROR(Status)){
        GOP->SetMode(GOP,0);
    }
    #ifdef PRINT
    else{
        Cout->OutputString(Cout,L"Get GOP failed.\n\r");
    }
    #endif


    return ExitBootServicesAndStartKernel(
        SystemTable,
        ImageHandle,
        KernelBuffer,
        GOP
    );
}

EFI_STATUS ExitBootServicesAndStartKernel(
    EFI_SYSTEM_TABLE *SystemTable,
    EFI_HANDLE ImageHandle,
    VOID *KernelEntry,
    EFI_GRAPHICS_OUTPUT_PROTOCOL *GOP
){
    EFI_STATUS Status;
    UINTN MemoryMapSize=0;
    UINTN MapKey;
    UINTN DescriptorSize;
    UINT32 DescriptorVersion;
    EFI_MEMORY_DESCRIPTOR *MemoryMap=NULL;

    EFI_GUID EfiSimpleFileSystemProtocolGuid=EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;

    Status=SystemTable->BootServices->GetMemoryMap(
        &MemoryMapSize,
        NULL,
        &MapKey,
        &DescriptorSize,
        &DescriptorVersion
    );
    if(Status!=EFI_BUFFER_TOO_SMALL){
        #ifdef PRINT
            Cout->OutputString(Cout, L"Initial GetMemoryMap failed\n\r");
        #endif
        return Status;
    }

    MemoryMapSize+=4*DescriptorSize;
    Status=SystemTable->BootServices->AllocatePool(
        EfiLoaderData,
        MemoryMapSize,
        (VOID**)&MemoryMap
    );

    if(EFI_ERROR(Status)){
        #ifdef PRINT
            Cout->OutputString(Cout, L"AllocatePool for MemoryMap failed\n\r");
        #endif
        return Status;
    }


    INTN RetryCount=MAX_RETRY_COUNT;
    while(RetryCount-->0){
        Status=BootService->ExitBootServices(ImageHandle,MapKey);
        if(Status==EFI_SUCCESS){
            break;
        }

        #ifdef PRINT
            Cout->OutputString(Cout,L"ExitBootServices failed, retrying...\n\r");
        #endif

        Status=SystemTable->BootServices->GetMemoryMap(
            &MemoryMapSize,
            MemoryMap,
            &MapKey,
            &DescriptorSize,
            &DescriptorVersion
        );
        
        if(EFI_ERROR(Status)){
            SystemTable->BootServices->FreePool(MemoryMap);
            return Status;
        }
    }

    if(EFI_ERROR(Status)){
        BootService->FreePool(MemoryMap);
        #ifdef PRINT
            Cout->OutputString(Cout,L"Try ExitBootServices failed.\n\r");
        #endif
        return Status;
    }

    static PERILUNE_MEMORY_DATA MemoryData;
    MemoryData.MemoryMapSize=MemoryMapSize;
    MemoryData.DescriptorSize=DescriptorSize;
    MemoryData.DescriptorVersion=DescriptorVersion;
    MemoryData.MemoryMap=MemoryMap;
    FindAcpiTables(SystemTable,&MemoryData.AcpiData);

    static PERILUNE_FRAME_BUFFER_INFO FrameBufferInfo={};
    if(GOP){
        FrameBufferInfo.FrameBufferBase=GOP->Mode->FrameBufferBase;
        FrameBufferInfo.FrameBufferSize=GOP->Mode->FrameBufferSize;
        FrameBufferInfo.HorizontalResolution=
            GOP->Mode->Info->HorizontalResolution;
        FrameBufferInfo.VerticalResolution=GOP->Mode->Info->VerticalResolution;
        FrameBufferInfo.PixelsPerScanLine=GOP->Mode->Info->PixelsPerScanLine;
        FrameBufferInfo.PixelFormat=GOP->Mode->Info->PixelFormat;
    }

    __asm__(
        "mov %0, %%rdi \n"
        "mov %1, %%rsi \n"
        "call *%2"
        : 
        : "r" (&MemoryData), "r" (&FrameBufferInfo), "r" (KernelEntry)
        : "rdi", "rsi"
    );

while(1){
__asm__("hlt");
}

    return EFI_SUCCESS;
}

EFI_STATUS LoadKernel(
    EFI_SYSTEM_TABLE *SystemTable,
    EFI_HANDLE DeviceHandle,
    CHAR16 *Filename,
    VOID **Buffer,
    UINTN *FileSize
){
    EFI_FILE_PROTOCOL *Volume=NULL;
    EFI_FILE_PROTOCOL *File=NULL;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Fs=NULL;
    EFI_STATUS Status;

    EFI_GUID EfiFileInfoGuid=EFI_FILE_INFO_GUID;
    EFI_GUID EfiSimpleFileSystemProtocolGuid=EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;

    Status=BootService->HandleProtocol(
        DeviceHandle,
        &EfiSimpleFileSystemProtocolGuid,
        (VOID**)&Fs
    );
    if(EFI_ERROR(Status)){
        #ifdef PRINT
            Cout->OutputString(Cout,L"Get DeviceHandle failed.\n\r");
        #endif
        return Status;
    }

    Status=Fs->OpenVolume(Fs,&Volume);
    if(EFI_ERROR(Status)){
        #ifdef PRINT
            Cout->OutputString(Cout,L"OpenVolume failed.\n\r");
        #endif
        return Status;
    }

    Status=Volume->Open(
        Volume,
        &File,
        Filename,
        EFI_FILE_MODE_READ,
        0
    );
    if(EFI_ERROR(Status)){
        Volume->Close(Volume);
        #ifdef PRINT
            Cout->OutputString(Cout,L"Volume->Open failed.\n\r");
        #endif
        return Status;
    }

    EFI_FILE_INFO *FileInfo=NULL;
    UINTN InfoSize=0;

    Status=File->GetInfo(
        File,
        &EfiFileInfoGuid,
        &InfoSize,
        NULL
    );
    if(EFI_ERROR(Status)&&Status!=EFI_BUFFER_TOO_SMALL){
        File->Close(File);
        Volume->Close(Volume);
        #ifdef PRINT
            Cout->OutputString(Cout,L"First GetInfo failed.\n\r");
        #endif
        return Status;
    }

    Status=BootService->AllocatePool(EfiLoaderData,InfoSize,(VOID**)&FileInfo);
    if(EFI_ERROR(Status)){
        File->Close(File);
        Volume->Close(Volume);
        #ifdef PRINT
            Cout->OutputString(Cout,L"AllocatePool for FileInfo failed.\n\r");
        #endif
        return Status;
    }

    Status=File->GetInfo(
        File,
        &EfiFileInfoGuid,
        &InfoSize,
        FileInfo
    );
    if(EFI_ERROR(Status)){
        BootService->FreePool(FileInfo);
        File->Close(File);
        Volume->Close(Volume);
        #ifdef PRINT
            Cout->OutputString(Cout,L"Second GetInfo failed.\n\r");
        #endif
        return Status;
    }

    *FileSize=FileInfo->FileSize;
    BootService->FreePool(FileInfo);

    Status=BootService->AllocatePool(
        EfiLoaderData,
        *FileSize,
        Buffer
    );
    if(EFI_ERROR(Status)){
        File->Close(File);
        Volume->Close(Volume);
        #ifdef PRINT
            Cout->OutputString(Cout,L"Second AllocatePool failed.\n\r");
        #endif
        return Status;
    }

    UINTN ReadSize=*FileSize;
    Status=File->Read(File,&ReadSize,*Buffer);
    if(EFI_ERROR(Status)||ReadSize!=*FileSize){
        BootService->FreePool(*Buffer);
        *Buffer=NULL;
        #ifdef PRINT
            Cout->OutputString(Cout,L"File->Read failed.\n\r");
        #endif
    }

    File->Close(File);


    VOID *EntryPoint=NULL;
    Status=ParseElfAndLoad(SystemTable,*Buffer,&EntryPoint);
    if(EFI_ERROR(Status)){
        BootService->FreePool(*Buffer);
        *Buffer=NULL;
        #ifdef PRINT
            Cout->OutputString(Cout,L"ELF parsing failed.\n\r");
        #endif
        return Status;
    }

    BootService->FreePool(*Buffer);

    *Buffer=EntryPoint;

    #ifdef PRINT
        Cout->OutputString(Cout,L"ELF loaded successfully.\n\r");
    #endif

    return EFI_SUCCESS;
}

#define ELF_MAGIC 0x464C457F
typedef struct {
    UINT8  e_ident[16];
    UINT16 e_type;
    UINT16 e_machine;
    UINT32 e_version;
    UINT64 e_entry;
    UINT64 e_phoff;
    UINT64 e_shoff;
    UINT32 e_flags;
    UINT16 e_ehsize;
    UINT16 e_phentsize;
    UINT16 e_phnum;
    UINT16 e_shentsize;
    UINT16 e_shnum;
    UINT16 e_shstrndx;
}Elf64_Ehdr;

typedef struct {
    UINT32 p_type;
    UINT32 p_flags;
    UINT64 p_offset;
    UINT64 p_vaddr;
    UINT64 p_paddr;
    UINT64 p_filesz;
    UINT64 p_memsz;
    UINT64 p_align;
}Elf64_Phdr;


EFI_STATUS ParseElfAndLoad(
    EFI_SYSTEM_TABLE *SystemTable,
    VOID *ElfData,
    VOID **EntryPoint
){
    Elf64_Ehdr *ehdr=(Elf64_Ehdr*)ElfData;
    if(*(UINT32*)ehdr->e_ident!=0x464C457F){
        #ifdef PRINT
            Cout->OutputString(Cout,L"Invalid ELF magic.\n\r");
        #endif
        return EFI_LOAD_ERROR;
    }

    if(ehdr->e_ident[4]!= 2||ehdr->e_type!=2) {
        #ifdef PRINT
            Cout->OutputString(Cout, L"Not 64-bit executable.\n\r");
        #endif
        return EFI_UNSUPPORTED;
    }

    Elf64_Phdr *phdr=(Elf64_Phdr*)((UINT8*)ElfData+ehdr->e_phoff);

    for(UINT16 i=0;i<ehdr->e_phnum;i++){
        if(phdr[i].p_type!=1)continue; // PT_LOAD

        UINT8 *seg_src=(UINT8*)ElfData+phdr[i].p_offset;
        UINT8 *seg_dest=(UINT8*)phdr[i].p_vaddr;

        BootService->CopyMem(seg_dest,seg_src,phdr[i].p_filesz);

        if(phdr[i].p_memsz>phdr[i].p_filesz){
            UINT8 *bss_start=seg_dest+phdr[i].p_filesz;
            UINTN bss_size=phdr[i].p_memsz-phdr[i].p_filesz;
            BootService->SetMem(bss_start,bss_size,0);
        }

        // #ifdef PRINT
        //     CHAR16 dbg[64];
        //     UINTN len=0;
        //     Cout->OutputString(Cout,L"Loaded segment at ");
        //     Cout->OutputString(Cout,L"\n\r");
        // #endif
    }

    *EntryPoint=(VOID*)ehdr->e_entry;
    return EFI_SUCCESS;
}

EFI_STATUS FindAcpiTables(
    EFI_SYSTEM_TABLE *SystemTable,
    PERILUNE_ACPI_DATA *AcpiData
){
    EFI_GUID Acpi20Guid=EFI_ACPI_20_TABLE_GUID;
    EFI_GUID AcpiGuid=ACPI_TABLE_GUID;

    AcpiData->RSDP=0;
    AcpiData->XSDT=0;
    AcpiData->FADT=0;
    AcpiData->MADT=0;
    AcpiData->MCFG=0;

    for(UINTN i=0;i<SystemTable->NumberOfTableEntries;i++){
        EFI_CONFIGURATION_TABLE *table=&SystemTable->ConfigurationTable[i];

        if(CompareGUID(&table->VendorGuid,&Acpi20Guid)){
            AcpiData->RSDP=(EFI_PHYSICAL_ADDRESS)table->VendorTable;
        }
        else if(CompareGUID(&table->VendorGuid,&AcpiGuid)){
            AcpiData->RSDP=(EFI_PHYSICAL_ADDRESS)table->VendorTable;
        }
    }
    if(AcpiData->RSDP==0){
        return EFI_NOT_FOUND;
    }

    return EFI_SUCCESS;
}

INTN CompareGUID(
    const EFI_GUID *a,
    const EFI_GUID *b
){
    if(
        *(UINTN*)a==*(UINTN*)b&&
        *(UINT64*)((void*)a+8)==*(UINT64*)((void*)b+8)
    ){
        return 1;
    }
    return 0;
}


/*
#define PrintC(tab,buf,ch){\
    buf[0]=ch,buf[1]='\0';\
    tab->ConOut->OutputString(Cout,buf);\
}
#define PrintS(tab,buf){\
    tab->ConOut->OutputString(Cout,buf);\
}
#define PrintEndl(tab,buf){\
    buf[0]='\n',buf[1]='\r',buf[2]='\0';\
    tab->ConOut->OutputString(Cout,buf);\
}
*/