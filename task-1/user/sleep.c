#include "kernel/types.h"
#include "user/user.h"
int main(int argc, char *argv[])
{
    if(argc!=2){
        fprintf(2,"usage: sleep ticks\n");//error message according to the screenshot sent
        exit(1);
    }
    int c=0;
    char *d=argv[1];//argv[1] stores the number that we enter for eg: 10
    while(*d!='\0'){
        int n=(int)*d;
        if(n<48||n>57){
            fprintf(2,"sleep: invalid number\n");
            exit(1);
        }
        c=c*10+(n-48);
        d++;
    }
    pause(c);
    printf("paused for %d seconds\n",c/10);
    exit(0);
}