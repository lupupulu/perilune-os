#include "memory.h"

#ifndef MAX_MEMORY_DESCRIPTOR
#define MAX_MEMORY_DESCRIPTOR 256
#endif
static memory_descriptor memory[MAX_MEMORY_DESCRIPTOR];
static uint64 memory_count;
/*
inline static void memory_init(void *start_addr,uint64 size){
    uint64 tmp=size;
    uint64 bits=0;
    while(tmp){
        tmp>>=1;
        bits++;
    }
    if(size^(1<<bits)){
        bits++;
    }

    *(uint64*)start_addr=(1<<(bits+1))/8;
}
*/
void memory_descriptor_init(PERILUNE_MEMORY_DATA *memory_data){
    memory_count=0;
    UINTN n=memory_data->MemoryMapSize/memory_data->DescriptorSize;
    EFI_MEMORY_DESCRIPTOR *now=memory_data->MemoryMap;
    for(UINTN i=0;i<n;i++){
        if(TYPE_USABILITY_MASK&(1<<now->Type)&&now->PhysicalStart!=0x100000){
            memory[memory_count].start_addr=(void*)now->PhysicalStart;
            memory[memory_count].size=now->NumberOfPages*4096;
            memory[memory_count].used=0;
            // memory[memory_count].virtual_start_addr=;
            memory[memory_count].head->start=
                (void*)now->PhysicalStart+sizeof(memory_list_node);
            memory[memory_count].head->size=0;
            memory[memory_count].head->next=NULL;
            memory[memory_count].head->last=NULL;
            memory[memory_count].head->buf_n=memory_count;

            memory_count++;
        }
        now=(void*)now+memory_data->DescriptorSize;
    }
}

void *kmalloc_align(uint64 size,uint64 align){
    for(int i=memory_count-1;i>=0;i--){
        if(size>memory[i].size-memory[i].used){
            continue;
        }
        memory_list_node *now=memory[i].head;
        while(now->next){
            void *now_end=now->start+now->size+sizeof(memory_list_node);
            void *possible_next=now_end+(align-((uint64)now_end)%align)%align;
            memory_list_node *new_node=possible_next-sizeof(memory_list_node);
            if(
            (uint64)possible_next<(uint64)now->next->start&&
            (uint64)now->next->start-(uint64)possible_next>=size&&
            (uint64)possible_next+size<
                (uint64)memory[i].start_addr+memory[i].size
            ){
                new_node->start=possible_next;
                new_node->size=size;

                new_node->next=now->next;
                new_node->last=now;

                new_node->next->last=new_node;

                new_node->buf_n=i;

                now->next=new_node;

                memory[i].used+=size;
                return new_node->start;
            }
            now=now->next;
        }
        void *now_end=now->start+now->size+sizeof(memory_list_node);
        void *possible_next=now_end+(align-((uint64)now_end)%align)%align;
        memory_list_node *new_node=possible_next-sizeof(memory_list_node);
        if(possible_next+size<memory[i].start_addr+memory[i].size){
            new_node->start=possible_next;
            new_node->size=size;

            new_node->next=now->next;
            new_node->last=now;

            new_node->buf_n=i;

            now->next=new_node;
            memory[i].used+=size;
            return new_node->start;
        }
    }

    return NULL;
}

void *krealloc_align(void *src,uint64 size,uint64 align){
    if(!src){
        return kmalloc_align(size,align);
    }
    memory_list_node *node=src-sizeof(memory_list_node);
    int redistribution=0;
    if(
        (uint64)node->start%align||
        (node->next&&node->start+size>=node->next->start)||(
        !node->next&&
        node->start+size>=
            memory[node->buf_n].start_addr+memory[node->buf_n].size
        )
    ){
        void *p=kmalloc_align(size,align);
        if(!p){
            return NULL;
        }
        kmemcpy(p,src,node->size);
        kfree(src);
        return p;
    }else{
        memory[node->buf_n].used-=node->size;
        node->size=size;
        memory[node->buf_n].used+=node->size;
        return src;
    }
    return NULL;
}

void kfree(void *ptr){
    memory_list_node *now=ptr-sizeof(memory_list_node);
    void *last=now->last;
    if(now->last){
        now->last=now->next;
    }
    if(now->next){
        now->next->last=last;
    }
    memory[now->buf_n].used-=now->size;
    return ;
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
    template|=template<<8;
    template|=template<<16;
    template|=template<<32;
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

void kmemcpy(void *dst,const char *src,uint64 size){
    uint8 *a=dst;
    if((uint64)a%8&&(uint64)src%8){
        for(uint64 i=0;i<size;i+=8){
            ((uint64*)a)[i]=((uint64*)src)[i];
        }
        for(uint64 i=size-size%8;i<size;i++){
            a[i]=src[i];
        }
        return ;
    }
    for(uint64 i=0;i<size;i++){
        a[i]=src[i];
    }
}