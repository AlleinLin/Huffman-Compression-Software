#include <iostream>
#include "Encode.h"
#include "Decode.h"
using namespace std;

void file_size(char *srcFilePath,char *desFilePath,int flag){
    FILE *fp = fopen(srcFilePath,"r");

    fseek(fp,0L,SEEK_END);
    double srcSize = (double)ftell(fp);
    fclose(fp);

    fp = fopen(desFilePath,"r");

    fseek(fp,0L,SEEK_END);
    double desSize = (double)ftell(fp);
    fclose(fp);
    printf("before:%.2fK\n",srcSize/1024);
    printf("after:%.2fK\n",desSize/1024);
    if(flag == 1){
        printf("rate:%.2f%%\n",(1-desSize/srcSize)*100);
    }
}
int main(int argc, char **argv) {
    if(argc != 4){
        cout<<"yz -e /srcFilePath /desFilePath"<<endl;
        cout<<"yz -d /srcFilePath /desFilePath"<<endl;
        return 0;
    }
    for(int i=0;i<argc;i++){
        printf("%s\n",argv[i]);
    }
    char src[200];
    char des[200];
    strcpy(src,argv[2]);
    strcpy(des,argv[3]);
    printf("%s %s\n",src,des);

    Encode ec;
    Decode dc;

    //Ñ¹Ëõ
    if(!strcmp(argv[1],"-e")){
        ec.Main(src,des);
        file_size(src,des,1);
    }
    //½âÑ¹
    else if(!strcmp(argv[1],"-d")){
        dc.Main(src,des);
        file_size(src,des,0);
    }
    else{
        cout<<"src -e /srcFilePath /desFilePath"<<endl;
        cout<<"src -d /srcFilePath /desFilePath"<<endl;
        return 0;
    }
    return 0;
}
