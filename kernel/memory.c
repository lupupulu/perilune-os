#include "memory.h"

void memory_descriptor_init(
    memory_descriptor *final_buf,
    PERILUNE_MEMORY_DATA *memory_data,
    uint64 *buf_n
){
    UINT64 memory_size=0;

    UINTN n=memory_data->MemoryMapSize/memory_data->DescriptorSize;

    UINTN list[n+1];
    memory_descriptor buf[n+1];
    uint64 buf_cnt=0;

    buf[0].start_addr=(void*)0xFFFFFFFFFFFFFFFF;
    buf[0].size=0;
    list[0]=0;

    EFI_MEMORY_DESCRIPTOR *now=memory_data->MemoryMap;

    for(UINTN i=0;i<n;i++){
        if(!TYPE_USABILITY_MASK&(1<<now->Type)){
            continue;
        }

        UINTN node=0;
        while(now->PhysicalStart<(uint64)buf[node].start_addr){
            if((uint64)buf[node].start_addr+buf[node].size==now->PhysicalStart){
                buf[node].size+=now->NumberOfPages*4096;
                goto L;
            }
            node=list[node];
            if(!node){
                break;
            }
        }

        buf_cnt++;

        buf[buf_cnt].start_addr=(void*)now->PhysicalStart;
        buf[buf_cnt].size=now->NumberOfPages*4096;

        list[buf_cnt]=list[node];
        list[node]=buf_cnt;

        L:
        memory_size+=now->NumberOfPages;
        now=(void*)now+memory_data->DescriptorSize;
    }

    UINTN node=1;
    n=0;
    while(node){
        UINTN next=list[node];
        while(next){
            if(buf[next].start_addr!=buf[node].start_addr+buf[node].size){
                break;
            }
            buf[node].size+=buf[next].size;
            list[node]=list[next];
            next=list[next];
        }

        final_buf[n].start_addr=buf[node].start_addr;
        final_buf[n].size=buf[node].size;
        n++;

        node=list[node];
    }
    *buf_n=n;
}