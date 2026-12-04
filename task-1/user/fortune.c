#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  char b[128];
  int r;
  r = fortune(b, sizeof(b));
  if(r<0){
    fprintf(2,"Fortune call has failed. The odds are not in your favour.\n");
    exit(1);
  }else
    printf("%s\n",b);
  exit(0);
}