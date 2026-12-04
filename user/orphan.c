#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int wpid = fork();
  if(wpid < 0){
    fprintf(2, "orphan: fork failed\n");
    exit(1);
  }

  if(wpid == 0){
    pause(10);
    exit(7);
  }

  int status = waitpid(wpid);
  printf("waitpid reaped child %d with status %d\n", wpid, status);

  int pid = fork();
  if(pid < 0){
    fprintf(2, "orphan: fork failed\n");
    exit(1);
  }

  if(pid == 0){
    for(int i = 0; i < 5; i++){
      pause(20);
    }
    int ppid = getppid();
    if(ppid == 1){
      printf("reparented: my parent is now 1\n");
    } else {
      printf("parent pid: %d\n", ppid);
    }
    exit(0);
  }

  exit(0);
}