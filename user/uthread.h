#ifndef UTHREAD_H
#define UTHREAD_H

#define MAX_THREAD  8
#define STACK_SIZE  8192

enum tstate { T_FREE, T_RUNNABLE, T_RUNNING, T_ZOMBIE };

struct tcontext {
  uint64 ra;
  uint64 sp;
  uint64 s0;
  uint64 s1;
  uint64 s2;
  uint64 s3;
  uint64 s4;
  uint64 s5;
  uint64 s6;
  uint64 s7;
  uint64 s8;
  uint64 s9;
  uint64 s10;
  uint64 s11;
};

struct thread {
  int tid;
  enum tstate state;
  struct tcontext context;
  void (*fn)(void *);
  void *arg;
  char stack[STACK_SIZE];
};

struct thread_mutex {
  int locked;
  int owner;
};

void thread_init(void);
int  thread_create(void (*fn)(void *), void *arg);
void thread_yield(void);
int  thread_join(int tid);
void thread_exit(void);

void thread_mutex_init(struct thread_mutex *m);
void thread_mutex_lock(struct thread_mutex *m);
void thread_mutex_unlock(struct thread_mutex *m);

#endif
