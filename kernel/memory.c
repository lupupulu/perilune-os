#include "memory.h"

static memory_descriptor buf[256];
static uint64 buf_cnt;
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
    UINTN n=memory_data->MemoryMapSize/memory_data->DescriptorSize;
    EFI_MEMORY_DESCRIPTOR *now=memory_data->MemoryMap;
    for(UINTN i=0;i<n;i++){
        if(TYPE_USABILITY_MASK&(1<<now->Type)&&now->PhysicalStart!=0x100000){
            buf[buf_cnt].start_addr=(void*)now->PhysicalStart;
            buf[buf_cnt].size=now->NumberOfPages*4096;
            buf[buf_cnt].used=0;
            // buf[buf_cnt].virtual_start_addr=;
            buf[buf_cnt].head->start=
                (void*)now->PhysicalStart+sizeof(memory_list_node);
            buf[buf_cnt].head->size=0;
            buf[buf_cnt].head->next=NULL;
            buf[buf_cnt].head->last=NULL;
            buf_cnt++;
        }
        now=(void*)now+memory_data->DescriptorSize;
    }
}

void *kmalloc(uint64 size,uint64 align){
    for(int i=buf_cnt-1;i>=0;i--){
        if(size>buf[i].size-buf[i].used){
            continue;
        }
        memory_list_node *now=buf[i].head;
        while(now->next){
            void *now_end=now->start+now->size+sizeof(memory_list_node);
            void *possible_next=now_end+(align-((uint64)now_end)%align)%align;
            memory_list_node *new_node=possible_next-sizeof(memory_list_node);
            if(
                (uint64)now->next->start-(uint64)possible_next>=size&&
                (uint64)possible_next+size<(uint64)buf[i].start_addr+buf[i].size
            ){
                new_node->start=possible_next;
                new_node->size=size;

                new_node->next=now->next;
                new_node->last=now;

                new_node->next->last=new_node;

                now->next=new_node;

                buf[i].used+=size;
                return new_node->start;
            }
            now=now->next;
        }
        void *now_end=now->start+now->size+sizeof(memory_list_node);
        void *possible_next=now_end+(align-((uint64)now_end)%align)%align;
        memory_list_node *new_node=possible_next-sizeof(memory_list_node);
        if(possible_next+size<buf[i].start_addr+buf[i].size){
            new_node->start=possible_next;
            new_node->size=size;

            new_node->next=now->next;
            new_node->last=now;

            now->next=new_node;
            buf[i].used+=size;
            return new_node->start;
        }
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
    for(int i=buf_cnt-1;i>=0;i--){
        if(buf[i].start_addr<=ptr&&buf[i].start_addr+buf[i].size>ptr){
            buf[i].used-=now->size;
            break;
        }
    }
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
    for(uint64 i=0;i<size;i++){
        a[i]=src[i];
    }
}