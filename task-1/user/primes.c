#include "kernel/types.h"
#include "user/user.h"
void __attribute__((noreturn)) pipeline(int lfd) // gcc has the habit of classifying this as accidental infinite recursion cuz there's no explicit return statement therefore specifying
{
  int p;
  if (read(lfd, &p, sizeof(int))!=sizeof(int)) {//terminating condition basically when nothing more is written into the pipe and it is closed
    close(lfd);
    exit(0);
  }
  printf("pid %d \t prime %d\n", getpid(), p);
  int r[2];
  pipe(r);
  int pid=fork();
  if (pid==0) {
    close(lfd);
    close(r[1]);
    pipeline(r[0]);
  }else{
    close(r[0]);
    int n;
    while (read(lfd, &n, sizeof(int))==sizeof(int)) {
      if (n%p!=0) {
        write(r[1], &n, sizeof(int));// writing all the non multiples into the pipe
      }
    }
    close(lfd);
    close(r[1]);
    wait(0);//waiting for child process to terminate to avoid zombie process
    exit(0);
  }
}
int main(void)
{
  int p[2];
  pipe(p);
  int pid=fork();
  if (pid==0) {//Child process
    close(p[1]);
    pipeline(p[0]);
  }else{//Parent process
    close(p[0]);//closing read end and parent pipe writes the first prime aka 2
    for (int i=2; i<=100; i++) {
      write(p[1], &i, sizeof(int));
    }
    close(p[1]);
    wait(0);
    exit(0);
  }
}
