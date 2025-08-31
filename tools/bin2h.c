#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc,char **argv){
    if(argc!=4){
        return 0;
    }

    FILE *in=fopen(argv[1],"rb");
    if(!in){
        perror("Input file error\n");
        return 1;
    }

    FILE *out=fopen(argv[2],"a");
    if(!out){
        fclose(in);
        perror("Output file error\n");
        return 1;
    }

    struct stat st;
    stat(argv[1],&st);
    unsigned char *buf=malloc(st.st_size);
    fread(buf,st.st_size,1,in);
    fclose(in);
    
    fprintf(out,"unsigned char %s[]={",argv[3]);
    for(size_t i=0;i<st.st_size;i++){
        fprintf(out,"%u",buf[i]);
        if(i!=st.st_size-1){
            fprintf(out,",");
        }
    }
    fprintf(out,"};\n");


    free(buf);
    fclose(out);


    return 0;
}