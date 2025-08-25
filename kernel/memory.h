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

typedef struct {
    void *start_addr;
    unsigned long long size;
    // void *virtual_start_addr;
}memory_descriptor;

void memory_descriptor_init(
    memory_descriptor *buf,
    PERILUNE_MEMORY_DATA *memory_data,
    uint64 *buf_n
);

void kmemset(void *p,uint8 v,uint64 size);
int64 kmemcmp(const void *a,const void *b,uint64 size);

#endif