#ifndef GETPROC_H
#define GETPROC_H

#include "kernel/types.h"


struct procinfo {
  int pid;
  int state;     
  uint64 sz;
  char name[16];
};

#endif

