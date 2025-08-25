#include "print.h"

extern const unsigned char font_data[];
#include "font.h"

typedef struct {
    uint32 width;
    uint32 height;
    const uint8 *font_data;
}font_t;

static const font_t font={.width=8,.height=16,.font_data=font_data};

static inline int get_font_pixel(const font_t *font,int x,int y,char c){
    if(x>=font->width||y>=font->height){
        return -1;
    }

    uint32 char_offset=(uint32)c*(font->width*font->height/8);
    
    uint32 pixel_index=y*font->width+x;
    uint32 byte_index=char_offset+(pixel_index/8);
    uint32 bit_index=7-(pixel_index%8);
    uint8 data_byte=font->font_data[byte_index];
    
    return (data_byte>>bit_index)&1;
}

void draw_pixel(
    PERILUNE_FRAME_BUFFER_INFO *FrameBuffer,
    uint32 x,
    uint32 y,
    uint32 color
){
    uint64 pixel_offset=y*FrameBuffer->PixelsPerScanLine+x;

    switch(FrameBuffer->PixelFormat){
        case PixelRedGreenBlueReserved8BitPerColor:
            *((uint32*)(FrameBuffer->FrameBufferBase+pixel_offset*4))=color;
            break;

        case PixelBlueGreenRedReserved8BitPerColor:
            uint8 b=(color>>16)&0xFF;
            uint8 g=(color>>8)&0xFF;
            uint8 r=color&0xFF;
            uint32 bgr_color=(r<<16)|(g<<8)|b;
            *((uint32*)(FrameBuffer->FrameBufferBase+pixel_offset*4))=bgr_color;
            break;

        case PixelBitMask:
            *((uint32*)(FrameBuffer->FrameBufferBase+pixel_offset*4))=color;
            break;

        default:
            break;
    }
}

void draw_char(
    PERILUNE_FRAME_BUFFER_INFO *FrameBuffer,
    uint32 x,
    uint32 y,
    uint32 zoom,
    char c
){
    for(int i=0;i<font.height;i++){
        for(int j=0;j<font.width;j++){
            uint32 color=0xFF808080;
            if(get_font_pixel(&font,j,i,c)>0){
                color=0;
            }
            for(int k=0;k<zoom;k++){
                for(int l=0;l<zoom;l++){
                    draw_pixel(FrameBuffer,x+j*zoom+k,y+i*zoom+l,color);
                }
                draw_pixel(FrameBuffer,x+j*zoom+k,y+i*zoom+zoom,0);
            }
        }
    }
}

void draw_str(
    PERILUNE_FRAME_BUFFER_INFO *FrameBuffer,
    uint32 y,
    const char *p
){
    uint32 x=0;
    uint64 i=0;
    while(p[i]){
        draw_char(FrameBuffer,x+i*font.width,y,1,p[i]);
        i++;
    }
}



#define min(a,b) ((a)<(b)?(a):(b))

typedef struct {
    uint16 x;
    uint16 y;
    uint16 w;
    uint16 h;
    PERILUNE_FRAME_BUFFER_INFO *FrameBuffer;

    uint32 start_ptr;
    uint32 end_ptr;
    char *buffer;
}graphics_text_output_t;

#define BUFSIZ 1024
static char text_buffer[BUFSIZ];
static graphics_text_output_t out={
    .buffer=text_buffer,
    .start_ptr=0,
    .end_ptr=0
};

void draw_init(
    PERILUNE_FRAME_BUFFER_INFO *FrameBuffer,
    uint16 x,
    uint16 y,
    uint16 w,
    uint16 h
){
    if(x>=FrameBuffer->PixelsPerScanLine||y>=FrameBuffer->VerticalResolution){
        return ;
    }
    out.x=x;
    out.y=y;
    out.w=
        min(w,FrameBuffer->PixelsPerScanLine-x)/font.width*font.width;
    uint32 font_height=font.height+1;
    out.h=
        min(h,FrameBuffer->VerticalResolution-y)/font_height*font_height;
    out.FrameBuffer=FrameBuffer;
}

void draw_buffer(void){
    int32 px=out.x+out.w-font.width,py=out.y+out.h-font.height-1;
    uint32 i=out.end_ptr;
    while(1){
        if(py<=out.y){
            break;
        }
        switch(out.buffer[i]){
        case '\0':
            break;
        case '\n':
            for(px;px>=out.x;px-=font.width){
                draw_char(out.FrameBuffer,px,py,1,' ');
            }
            px=out.x+out.w-font.width;
            py-=(font.height+1);
            break;
        default:
            draw_char(out.FrameBuffer,px,py,1,out.buffer[i]);
            px-=font.width;
            break;
        }
        if(i==out.start_ptr){
            break;
        }
        if(i){
            i--;
        }else{
            i=BUFSIZ-1;
        }
    }
}

void kputs(const char *p){
    uint32 i=0;
    // uint32 line_start=0;
    // for(uint32 i=out.end_ptr;;i--){
    //     if(out.buffer[i]=='\n'){
    //         line_start=i+1;
    //         break;
    //     }else if(i==out.start_ptr){
    //         line_start=i;
    //         break;
    //     }else if(!i){
    //         i=BUFSIZ-1;
    //     }
    // }
    int a=out.start_ptr<=out.end_ptr;
    while(p[i]){
        // switch(p[i]){
        // case '\n':
        //     line_start=(i+1+line_start)%BUFSIZ;
        //     out.buffer[(i+out.end_ptr)%BUFSIZ]=p[i];
        //     break;
        // case '\r':
        //     out.end_ptr=line_start;
        //     break;
        // default:
        //     out.buffer[(i+out.end_ptr)%BUFSIZ]=p[i];
        //     break;
        // }
        out.buffer[(i+out.end_ptr)%BUFSIZ]=p[i];
        i++;
    }
    out.buffer[(i+out.end_ptr)%BUFSIZ]='\0';
    if(!a||i+out.end_ptr>BUFSIZ){
        out.start_ptr=(i+out.end_ptr)%BUFSIZ+1;
    }
    out.end_ptr=(i+out.end_ptr)%BUFSIZ;

    // draw_buffer();
}

void kputud(uint64 d){
    char buf[32];
    kputs(uint_to_str(buf,d));
}

void kputnud(uint64 d,uint8 n){
    char buf[32];
    kputs(uint_to_str_n(buf,d,n));
}

void kputd(int64 d){
    char buf[32];
    kputs(int_to_str(buf,d));
}

void kputnd(int64 d,uint8 n){
    char buf[32];
    kputs(int_to_str_n(buf,d,n));
}

void kputx(uint64 x){
    char buf[32];
    kputs(hex_to_str(buf,x));
}

void kputnx(uint64 x,uint8 n){
    char buf[32];
    kputs(hex_to_str_n(buf,x,n));
}

void kputc(char c){
    out.buffer[out.end_ptr]=c;
    out.end_ptr=(out.end_ptr+1)%BUFSIZ;
    out.buffer[out.end_ptr]='\0';
    if(out.start_ptr==out.end_ptr){
        out.start_ptr++;
    }
    // draw_buffer();
}

char *uint_to_str_n(char *buf,uint64 d,uint8 n){
    if(!d){
        buf[0]='0';
        for(int i=1;i<n;i++){
            buf[i]=' ';
        }
        buf[n]='\0';
        return buf;
    }
    int i=n;
    int p=0;
    if(d<0){
        d=-d;
        p=1;
    }
    while(d&&i){
        buf[--i]=d%10+'0';
        d/=10;
    }
    while(i){
        buf[--i]=' ';
    }
    buf[n]='\0';
    return buf;
}

char *uint_to_str(char *buf,uint64 d){
    if(!d){
        buf[0]='0';
        buf[1]='\0';
        return buf;
    }
    uint64 fd=d;
    int i=0;
    while(fd){
        i++;
        fd/=10;
    }
    buf[i--]='\0';
    while(d){
        buf[i--]=d%10+'0';
        d/=10;
    }
    return buf;
}

char *int_to_str_n(char *buf,int64 d,uint8 n){
    if(!d){
        buf[0]='0';
        for(int i=1;i<n;i++){
            buf[i]=' ';
        }
        buf[n]='\0';
        return buf;
    }
    int i=n;
    int p=0;
    if(d<0){
        d=-d;
        p=1;
    }
    while(d&&i){
        buf[--i]=d%10+'0';
        d/=10;
    }
    if(p&&i){
        buf[--i]='-';
    }
    while(i){
        buf[--i]=' ';
    }
    buf[n]='\0';
    return buf;
}

char *int_to_str(char *buf,int64 d){
    if(!d){
        buf[0]='0';
        buf[1]='\0';
        return buf;
    }
    uint64 fd=d;
    int i=0;
    if(fd<0){
        fd=-fd;
    }
    while(fd){
        i++;
        fd/=10;
    }
    if(d<0){
        buf[i]='-';
        buf[i+1]='\0';
    }else{
        buf[i]='\0';
    }
    i--;
    while(d){
        buf[i--]=d%10+'0';
        d/=10;
    }
    return buf;
}

char *hex_to_str_n(char *buf,uint64 p,uint8 n){
    const char *digits="0123456789ABCDEF";
    if(!p){
        buf[0]='0';
        buf[1]='x';
        for(int i=2;i<n+2;i++){
            buf[i]='0';
        }
        buf[n+2]='\0';
        return buf;
    }
    int i=n+2;
    buf[0]='0';
    buf[1]='x';
    while(p&&i){
        buf[--i]=digits[p%16];
        p/=16;
    }
    for(i=i-1;i>1;i--){
        buf[i]='0';
    }
    buf[n+2]='\0';
    return buf;
}

char *hex_to_str(char *buf,uint64 p){
    const char *digits="0123456789ABCDEF";
    if(!p){
        buf[0]='0';
        buf[1]='x';
        buf[2]='0';
        buf[3]='\0';
        return buf;
    }
    buf[0]='0';
    buf[1]='x';
    uint64 fd=p;
    int i=2;
    while(fd){
        i++;
        fd/=16;
    }
    buf[i--]='\0';
    while(p){
        buf[i--]=digits[p%16];
        p/=16;
    }
    return buf;
}