#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  uint64 a1, a2, a3;
  int *p1, *p2, *p3;
  int pid;

  printf("advanced mmap test start\n");

  a1 = mmap();
  a2 = mmap();
  a3 = mmap();

  if(a1 == 0 || a2 == 0 || a3 == 0){
    printf("mmap failed\n");
    exit(1);
  }

  printf("a1 = %p\n", (void*)a1);
  printf("a2 = %p\n", (void*)a2);
  printf("a3 = %p\n", (void*)a3);

  p1 = (int*)a1;
  p2 = (int*)a2;
  p3 = (int*)a3;

  *p1 = 11;
  *p2 = 22;
  *p3 = 33;

  printf("parent values: %d %d %d\n", *p1, *p2, *p3);

  pid = fork();
  if(pid < 0){
    printf("fork failed\n");
    exit(1);
  }

  if(pid == 0){
    printf("child reads: %d %d %d\n", *p1, *p2, *p3);

    *p1 = 111;
    *p2 = 222;
    *p3 = 333;

    printf("child writes: %d %d %d\n", *p1, *p2, *p3);

    if(munmap(a2) < 0)
      printf("child munmap a2 failed\n");
    else
      printf("child munmap a2 succeeded\n");

    exit(0);
  } else {
    wait(0);

    printf("parent after child: %d %d %d\n", *p1, *p2, *p3);

    if(munmap(a1) < 0)
      printf("parent munmap a1 failed\n");
    else
      printf("parent munmap a1 succeeded\n");

    if(munmap(a2) < 0)
      printf("parent munmap a2 failed (expected if child already unmapped only its own mapping and parent still has one, this should actually succeed)\n");
    else
      printf("parent munmap a2 succeeded\n");

    if(munmap(a3) < 0)
      printf("parent munmap a3 failed\n");
    else
      printf("parent munmap a3 succeeded\n");
  }

  exit(0);
}