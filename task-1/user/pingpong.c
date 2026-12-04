#include "kernel/types.h"
#include "user/user.h"
int main(int argc,char *argv[]){
    int p[2],c[2];//parent and child pipe arrays for the fds
    char x='1';//1 byte to pingpong
    pipe(p); pipe(c);//the parent and child pipes
    if(fork()==0){
        close(p[1]);
        close(c[0]);
        read(p[0],&x,1);
        printf("%d:received ping\n",getpid());
        write(c[1],&x,1);
        close(p[0]);
        close(c[1]);
        exit(0);
    }else {
        close(p[0]);
        close(c[1]);
        write(p[1], &x, 1);
        read(c[0], &x, 1);
        printf("%d: received pong\n", getpid());
        close(p[1]);
        close(c[0]);
        wait(0);
        exit(0);
    }
}