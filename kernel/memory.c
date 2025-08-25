#include "memory.h"

void memory_descriptor_init(
    memory_descriptor *buf,
    PERILUNE_MEMORY_DATA *memory_data,
    uint64 *buf_n
){
    UINTN n=memory_data->MemoryMapSize/memory_data->DescriptorSize;
    EFI_MEMORY_DESCRIPTOR *now=memory_data->MemoryMap;
    uint64 buf_cnt=0;
    for(UINTN i=0;i<n;i++){
        if(TYPE_USABILITY_MASK&(1<<now->Type)){
            buf[buf_cnt].start_addr=(void*)now->PhysicalStart;
            buf[buf_cnt].size=now->NumberOfPages*4096;
            // buf[buf_cnt].virtual_start_addr=;
            buf_cnt++;
        }
        now=(void*)now+memory_data->DescriptorSize;
    }

    *buf_n=buf_cnt;
}

void kmemset(void *p,uint8 v,uint64 size){
    if(size<16){
        for(uint64 i=0;i<size;i++){
            *(uint8*)(p+i)=v;
        }
        return ;
    }
    uint64 i=0;
    while((uint64)(p+i)%8){
        *(uint8*)(p+i)=v;
        i++;
    }
    uint64 template=v;
    v|=v<<8;
    v|=v<<16;
    v|=v<<32;
    for(i;i<size;i+=8){
        *(uint64*)(p+i)=template;
    }
    for(i;i<size;i++){
        *(uint8*)(p+i)=template;
    }
}

int64 kmemcmp(const void *pa,const void *pb,uint64 size){
    const uint8 *a=pa,*b=pb;
    for(uint64 i=0;i<size;i++){
        if(a[i]!=b[i]){
            return (a[i]<b[i])?-1:1;
        }
    }
    return 0;
}