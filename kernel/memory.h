#ifndef _MEMORY_H_
#define _MEMORY_H_

#include <efi.h>

#ifndef NULL
#define NULL ((void*)0)
#endif

#define TYPE_USABILITY_MASK 0b100000010011110

typedef signed   char      int8;
typedef unsigned char      uint8;
typedef signed   short     int16;
typedef unsigned short     uint16;
typedef signed   int       int32;
typedef unsigned int       uint32;
typedef signed   long long int64;
typedef unsigned long long uint64;

typedef struct memory_list_node{
    void *start;
    uint64 size;
    struct memory_list_node *next;
    struct memory_list_node *last;
    uint32 buf_n;
}memory_list_node;

typedef struct {
    void *start_addr;
    uint64 size;
    uint64 used;
    memory_list_node *head;
}memory_descriptor;

void memory_descriptor_init(PERILUNE_MEMORY_DATA *memory_data);

#ifndef MEMORY_DEFAULT_ALIGN
#define MEMORY_DEFAULT_ALIGN 16
#endif

void *kmalloc_align(uint64 size,uint64 align);
#define kmalloc(size) kmalloc_align(size,MEMORY_DEFAULT_ALIGN)
void *krealloc_align(void *src,uint64 size,uint64 align);
#define krealloc(src,size) krealloc_align(src,size,MEMORY_DEFAULT_ALIGN)
void kfree(void *ptr);

void kmemset(void *p,uint8 v,uint64 size);
int64 kmemcmp(const void *a,const void *b,uint64 size);
void kmemcpy(void *dst,const char *src,uint64 size);

#endif