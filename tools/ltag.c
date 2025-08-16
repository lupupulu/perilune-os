#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char **argv){
    if(argc!=3){
        printf("Argc is not 3.\n");
        return 1;
    }
    if(!strcmp(argv[1],argv[2])){
        printf("Input file can not be output file.\n");
        return 2;
    }
    FILE *in=fopen(argv[1],"r"),*out=fopen(argv[2],"w");
    if(!in){
        fclose(out);
        printf("Input file error.\n");
        return 3;
    }
    if(!out){
        fclose(in);
        printf("Output file error.\n");
        return 3;
    }

    int ch=0;
    int lrcheck=0,tag=0,line_start=0,skip=0;
    size_t line_cnt=1;
    while((ch=getc(in))!=EOF&&!feof(in)){
        if(line_start){
            if(ch=='_'){
                skip=1;
            }
            line_start=0;
        }
        if(tag&&ch!='\"'){
            tag=0;
        }
        switch(ch){
        case '\\':
            if(skip){
                break;
            }
            tag=1;
            break;
        case '\"':
            if(skip){
                break;
            }
            if(tag){
                tag=0;
                break;
            }
            lrcheck=!lrcheck;
            if(!lrcheck){
                break;
            }
            fprintf(out,"\"[%s:%lld] \"",argv[1],line_cnt);
            break;
        case '\n':
            line_start=1;
            line_cnt++;
            skip=0;
            break;
        }
        putc(ch,out);
    }

    fclose(in);
    fclose(out);

    return 0;
}