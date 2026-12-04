#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0; // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if (t == SBRK_EAGER || n < 0) {
    if (growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if (addr + n < addr)
      return -1;
    if (addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n) {
    if (killed(myproc())) {
      release(&tickslock);
      return -1;
    }
    sleep_prepare(&ticks);
    release(&tickslock);
    sleep();
    acquire(&tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}
//fortune function referring to previous functions syntax and variable types (64 bits)
uint64 sys_fortune(void){
  static char *hp[]={
    "We are only as strong as we are united, as weak as we are divided.",
    "Anything's possible if you've got enough nerve.",
    "It does not do well to dwell on dreams and forget to live.",
    "Happiness can be found even in the darkest of times, if one only remembers to turn on the light.",
    "Just because you have the emotional range of a teaspoon doesn't mean we all have.",
    "The poor toilet's never had anything as horrible as your head down it, it might be sick!",
    "Mischief managed.",
    "I solemnly swear that I am up to no good."
  };
  uint64 b;
  int n;
  argaddr(0,&b);
  argint(1,&n);
  if (n<=0)//bad ptr
    return -1;
  static uint seed=0;
  if (seed==0)
    seed=ticks+1;
  seed=seed*1664525+1013904223;//LCG algorithm for a randomiser
  char *q=hp[seed%8]; // to ensure index doesnt go out of bounds
  int l=strlen(q);
  if (l>n-1)//limiting size
    l= n-1;
  struct proc *p=myproc();
  char nul='\0';
  if(copyout(p->pagetable, p->sz, b, q, l)<0||
    copyout(p->pagetable, p->sz, b + l, &nul, 1)<0)//copying kernel page table to user page table basically mapping
    return -1;
  return l;
}
