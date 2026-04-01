#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/getproc.h"

static char *states[] = {
  "unused", "used", "sleep", "runnable", "run", "zombie"
};


int
main(void)
{
  struct procinfo p[64];
  int n = getprocs(p);

  printf("PID STATE SIZE NAME\n");

  for(int i = 0; i < n; i++){
    int st = p[i].state;
    if(st < 0 || st > 5)
      st = 0;

    printf("%d %s %lu %s\n",
           p[i].pid,
           states[st],
           (unsigned long)p[i].sz,
           p[i].name);
  }

  exit(0);
}

