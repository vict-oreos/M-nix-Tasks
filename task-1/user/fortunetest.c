#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  char b[256];
  char tiny[10];
  int r;
  r = fortune(b, sizeof(b));
  printf("Regular: \t %d \t %s\n", r, b);
  r = fortune(b, sizeof(b));
  printf("Regular: \t %d \t %s\n", r, b);
  r = fortune(tiny, sizeof(tiny));
  printf("Fun-sized: \t %d \t %s\n", r, tiny);
  r = fortune(b, 0);
  printf("Nothing: \t %d \t %s\n", r,b);
  r = fortune((char*)0x7fffffff0000, 32);
  printf("Bad ptr \t %d\n", r);
  exit(0);
}