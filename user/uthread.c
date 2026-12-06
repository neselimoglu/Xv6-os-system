#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "user/uthread.h"

static struct thread all_thread[MAX_THREAD];
static struct thread *current_thread;
static int next_tid = 1;

extern void thread_switch(uint64, uint64);

void
thread_init(void)
{

  current_thread = &all_thread[0];
  current_thread->tid = 0;
  current_thread->state = T_RUNNING;
}

static void
thread_schedule(void)
{
  struct thread *t, *next_thread;

  next_thread = 0;
  t = current_thread + 1;
  for(int i = 0; i < MAX_THREAD; i++){
    if(t >= all_thread + MAX_THREAD)
      t = all_thread;
    if(t->state == T_RUNNABLE){
      next_thread = t;
      break;
    }
    t = t + 1;
  }

  if(next_thread == 0){
    if(current_thread->state == T_RUNNING)
      return;
    printf("thread_schedule: no runnable threads\n");
    exit(1);
  }

  if(next_thread != current_thread){
    struct thread *prev = current_thread;
    next_thread->state = T_RUNNING;
    current_thread = next_thread;
    thread_switch((uint64)&prev->context, (uint64)&next_thread->context);
  } else {
    current_thread->state = T_RUNNING;
  }
}

static void
thread_start(void)
{
  struct thread *t = current_thread;
  t->fn(t->arg);
  thread_exit();
  exit(1);
}

int
thread_create(void (*fn)(void *), void *arg)
{
  struct thread *t;

  for(t = all_thread; t < all_thread + MAX_THREAD; t++){
    if(t->state == T_FREE)
      break;
  }
  if(t >= all_thread + MAX_THREAD)
    return -1;

  t->tid = next_tid++;
  t->fn = fn;
  t->arg = arg;
  memset(&t->context, 0, sizeof(t->context));
  t->context.ra = (uint64)thread_start;
  t->context.sp = ((uint64)(t->stack + STACK_SIZE)) & ~(uint64)0xf;
  t->state = T_RUNNABLE;
  return t->tid;
}

void
thread_yield(void)
{
  current_thread->state = T_RUNNABLE;
  thread_schedule();
}

void
thread_exit(void)
{

  current_thread->state = T_ZOMBIE;
  thread_schedule();
}

int
thread_join(int tid)
{
  struct thread *t;

  if(tid == current_thread->tid)
    return -1;

  for(t = all_thread; t < all_thread + MAX_THREAD; t++){
    if(t->state != T_FREE && t->tid == tid)
      break;
  }
  if(t >= all_thread + MAX_THREAD)
    return -1;

  while(t->state != T_ZOMBIE)
    thread_yield();

  t->state = T_FREE;
  return 0;
}

void
thread_mutex_init(struct thread_mutex *m)
{
  m->locked = 0;
  m->owner = -1;
}

void
thread_mutex_lock(struct thread_mutex *m)
{
  while(m->locked)
    thread_yield();
  m->locked = 1;
  m->owner = current_thread->tid;
}

void
thread_mutex_unlock(struct thread_mutex *m)
{
  if(!m->locked || m->owner != current_thread->tid){
    printf("thread_mutex_unlock: not the owner\n");
    exit(1);
  }
  m->owner = -1;
  m->locked = 0;
}
