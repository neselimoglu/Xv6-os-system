#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static void
run_branch(int root_pid)
{
  int cpid = getpid();
  int gpid = fork();
  if(gpid < 0){
    fprintf(2, "proctree: fork failed\n");
    exit(1);
  }

  if(gpid == 0){
    int gp_pid = getpid();
    wait(0);
    printf("L=2 P=%d PP=%d\n", gp_pid, cpid);
    exit(0);
  }

  wait(0);
  printf("L=1 P=%d PP=%d\n", cpid, root_pid);
  exit(0);
}

int
main(int argc, char *argv[])
{
  int root_pid = getpid();

  for(int i = 0; i < 2; i++){
    int pid = fork();
    if(pid < 0){
      fprintf(2, "proctree: fork failed\n");
      exit(1);
    }
    if(pid == 0){
      run_branch(root_pid);
    }
    wait(0);
  }
  
//wait(0);
//wait(0);

  printf("L=0 P=%d PP=-1\n", root_pid);
  exit(0);
}