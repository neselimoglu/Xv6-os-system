#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static void
check(char *name, int ok)
{
  printf("%s: %s\n", ok ? "PASS" : "FAIL", name);
}

int
main(int argc, char *argv[])
{
  int me = getpid();

  printf("--- getppid ---\n");
  printf("my pid=%d, my parent=%d\n", me, getppid());
  check("getppid > 0", getppid() > 0);

  printf("--- waitpid ---\n");
  check("waitpid(non-child) == -1", waitpid(99999) == -1);
  check("waitpid(self) == -1", waitpid(me) == -1);
  check("waitpid(0) == -1", waitpid(0) == -1);

  int a = fork();
  if(a == 0){
    pause(10);
    exit(3);
  }
  int b = fork();
  if(b == 0){
    pause(5);
    exit(4);
  }
  printf("children: a=%d (status 3), b=%d (status 4)\n", a, b);
  check("waitpid(b) returns 4", waitpid(b) == 4);
  check("waitpid(a) returns 3", waitpid(a) == 3);
  check("wait(0) after both reaped == -1", wait(0) == -1);
  check("waitpid(a) again == -1", waitpid(a) == -1);

  printf("--- ps ---\n");
  printf("ps(0):\n");
  check("ps(0) == 0", ps(0) == 0);
  printf("ps(me):\n");
  check("ps(me) == 0", ps(me) == 0);
  check("ps(99999) == -1", ps(99999) == -1);

  printf("--- kill2 ---\n");
  check("kill2(99999) == -1", kill2(99999, 9) == -1);
  check("kill2(0) == -1", kill2(0, 9) == -1);
  check("kill2(me, -1) == -1", kill2(me, -1) == -1);

  int c = fork();
  if(c == 0){
    pause(1000);
    exit(0);
  }
  pause(3);
  printf("child c=%d state before kill:\n", c);
  ps(c);
  check("kill2(c) == 0", kill2(c, 9) == 0);
  int st = waitpid(c);
  printf("killed child exit status: %d\n", st);
  check("killed child reaped (status -1)", st == -1);
  check("ps(c) after reap == -1", ps(c) == -1);

  int z = fork();
  if(z == 0)
    exit(0);
  pause(5);
  printf("child z=%d should be zombie:\n", z);
  ps(z);
  check("kill2(zombie) == -1", kill2(z, 9) == -1);
  waitpid(z);
  check("kill2(reaped) == -1", kill2(z, 9) == -1);

  exit(0);
}
