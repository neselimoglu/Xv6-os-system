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

static int
print_log(int pid)
{
  struct proclog_info info;

  if(proclog(pid, (uint64)&info) < 0){
    printf("proclog(%d): no such process (log is gone)\n", pid);
    return -1;
  }
  printf("pid=%d, %d transitions\n", info.pid, info.count);
  for(int i = 0; i < info.count; i++){
    printf("  %d: %s -> %s\n",
           (int)info.events[i].ticks,
           sname(info.events[i].old_state),
           sname(info.events[i].new_state));
  }
  return 0;
}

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
  pause(5);
  write(p[1], &c, 1);
  close(p[1]);
  pause(5);

  printf("child lifecycle (before reaping):\n");
  print_log(pid);

  wait(0);

  printf("after wait():\n");
  print_log(pid);

  exit(0);
}
