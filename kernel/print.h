#ifndef _PRINT_H_
#define _PRINT_H_

#include <efi.h>
#include "memory.h"

void draw_pixel(
    PERILUNE_FRAME_BUFFER_INFO *FrameBuffer,
    uint32 x,
    uint32 y,
    uint32 color
);

void draw_char(
    PERILUNE_FRAME_BUFFER_INFO *FrameBuffer,
    uint32 x,
    uint32 y,
    uint32 zoom,
    char c
);

void draw_str(
    PERILUNE_FRAME_BUFFER_INFO *FrameBuffer,
    uint32 y,
    const char *p
);

void draw_init(
    PERILUNE_FRAME_BUFFER_INFO *FrameBuffer,
    uint16 x,
    uint16 y,
    uint16 w,
    uint16 h
);

void draw_buffer(void);

void kputs(const char *p);
void kputud(uint64 d);
void kputnud(uint64,uint8 n);
void kputd(int64 d);
void kputnd(int64 d,uint8 n);
void kputx(uint64 x);
void kputnx(uint64 x,uint8 n);
void kputc(char c);

char *uint_to_str_n(char *buf,uint64 d,uint8 n);
char *uint_to_str(char *buf,uint64 d);
char *int_to_str_n(char *buf,int64 d,uint8 n);
char *int_to_str(char *buf,int64 d);
char *hex_to_str_n(char *buf,uint64 p,uint8 n);
char *hex_to_str(char *buf,uint64 p);



#endif