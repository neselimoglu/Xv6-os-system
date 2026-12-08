#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int p[2];
  char c = 'x';

  if(pipe(p) < 0){
    fprintf(2, "states: pipe failed\n");
    exit(1);
  }

  int pid = fork();
  if(pid < 0){
    fprintf(2, "states: fork failed\n");
    exit(1);
  }

  if(pid == 0){
    close(p[1]);
    read(p[0], &c, 1);   
    close(p[0]);
    exit(0);             
  }

  close(p[0]);
  pause(10);             
  write(p[1], &c, 1);   
  close(p[1]);
  pause(10);             

  printf("child lifecycle (before reaping):\n");
  proclog(pid);

  wait(0);

  printf("after wait():\n");
  if(proclog(pid) < 0)
    printf("no log for pid %d: zombie is gone\n", pid);

  exit(0);
}