#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "user/uthread.h"

static struct thread all_thread[MAX_THREAD];
static struct thread *current_thread;

extern void thread_switch(uint64, uint64);

void
thread_init(void)
{
  current_thread = &all_thread[0];
  current_thread->state = RUNNING;
}

void
thread_schedule(void)
{
  struct thread *t, *next_thread;

  next_thread = 0;
  t = current_thread + 1;
  for(int i = 0; i < MAX_THREAD; i++){
    if(t >= all_thread + MAX_THREAD)
      t = all_thread;
    if(t->state == RUNNABLE){
      next_thread = t;
      break;
    }
    t = t + 1;
  }

  if(next_thread == 0){
    if(current_thread->state == RUNNING)
      return;
    printf("thread_schedule: no runnable threads\n");
    exit(0);
  }

  if(current_thread != next_thread){
    next_thread->state = RUNNING;
    t = current_thread;
    current_thread = next_thread;
    thread_switch((uint64)&t->context, (uint64)&next_thread->context);
  }
}

void
thread_create(void (*func)())
{
  struct thread *t;

  for(t = all_thread; t < all_thread + MAX_THREAD; t++){
    if(t->state == FREE)
      break;
  }
  if(t >= all_thread + MAX_THREAD){
    printf("thread_create: no free thread\n");
    exit(1);
  }
  t->state = RUNNABLE;
  memset(&t->context, 0, sizeof(t->context));
  t->context.ra = (uint64)func;
  t->context.sp = (uint64)(t->stack + STACK_SIZE);
}

void
thread_yield(void)
{
  current_thread->state = RUNNABLE;
  thread_schedule();
}

void
thread_exit(void)
{
  current_thread->state = FREE;
  thread_schedule();
}