#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static char*
sname(int s)
{
  switch(s){
  case 0: return "UNUSED";
  case 1: return "USED";
  case 2: return "SLEEPING";
  case 3: return "RUNNABLE";
  case 4: return "RUNNING";
  case 5: return "ZOMBIE";
  default: return "UNKNOWN";
  }
}

int
main(int argc, char *argv[])
{
  int pid = fork();
  if(pid < 0){
    fprintf(2, "states: fork failed\n");
    exit(1);
  }

  if(pid == 0){
    pause(5);
    exit(0);
  }

  pause(2);
  struct proclog_info info;
  if(proclog(pid, (uint64)&info) < 0){
    fprintf(2, "states: proclog failed\n");
    wait(0);
    exit(1);
  }

  printf("pid=%d count=%d\n", info.pid, info.count);
  for(int i = 0; i < info.count; i++){
    printf("  %d: %s -> %s (tick %d)\n",
           i,
           sname(info.events[i].old_state),
           sname(info.events[i].new_state),
           (int)info.events[i].ticks);
  }

  wait(0);
  exit(0);
}