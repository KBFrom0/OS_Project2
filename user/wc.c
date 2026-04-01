#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[512];

void
wc(int fd, char *name,int show_l, int show_w, int show_c)
{
  int i, n;
  int l, w, c, inword;

  l = w = c = 0;
  inword = 0;
  while((n = read(fd, buf, sizeof(buf))) > 0){
    for(i=0; i<n; i++){
      c++;
      if(buf[i] == '\n')
        l++;
      if(strchr(" \r\t\n\v", buf[i]))
        inword = 0;
      else if(!inword){
        w++;
        inword = 1;
      }
    }
  }
  if(n < 0){
    printf("wc: read error\n");
    exit(1);
  }
    
  if(show_l) printf("%d ", l);
  if(show_w) printf("%d ", w);
  if(show_c) printf("%d ", c);

  
  if(name && name[0] != 0)
    printf("%s\n", name);
  else
    printf("\n");

}

int
main(int argc, char *argv[])
{
  int fd, i;

  int show_l = 0, show_w = 0, show_c = 0;

  // 1) parse options: wc [-l] [-w] [-c] ...files...
  i = 1;
  while(i < argc && argv[i][0] == '-'){
    
    if(argv[i][1] == 0)
      break;

    
    for(int j = 1; argv[i][j] != 0; j++){
      if(argv[i][j] == 'l') show_l = 1;
      else if(argv[i][j] == 'w') show_w = 1;
      else if(argv[i][j] == 'c') show_c = 1;
      else{
        fprintf(2, "Usage: wc [-l] [-w] [-c] [file ...]\n");
        exit(1);
      }
    }
    i++;
  }

  
  if(show_l == 0 && show_w == 0 && show_c == 0){
    show_l = show_w = show_c = 1;
  }

  // 3) if no files after options -> read stdin
  if(i >= argc){
    wc(0, "", show_l, show_w, show_c);
    exit(0);
  }

  // 4) process each file
  for(; i < argc; i++){
    if((fd = open(argv[i], 0)) < 0){
      fprintf(2, "wc: cannot open %s\n", argv[i]);
      exit(1);
    }
    wc(fd, argv[i], show_l, show_w, show_c);
    close(fd);
  }
  exit(0);
}

