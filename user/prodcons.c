#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "user/uthread.h"

#define BUF_SIZE    4
#define TOTAL_ITEMS 12
#define NCONSUMERS  2

static int buffer[BUF_SIZE];
static int head = 0;
static int tail = 0;
static int count = 0;
static int done = 0;
static struct thread_mutex m;

static int seen[TOTAL_ITEMS + 1];
static int consumed_by[NCONSUMERS + 1];

static void
producer(void *arg)
{
  (void)arg;
  for(int i = 1; i <= TOTAL_ITEMS; i++){
    for(;;){
      thread_mutex_lock(&m);
      if(count < BUF_SIZE)
        break;
      thread_mutex_unlock(&m);
      thread_yield();
    }
    buffer[head] = i;
    head = (head + 1) % BUF_SIZE;
    count++;
    printf("producer: put %d (count=%d)\n", i, count);
    thread_mutex_unlock(&m);
  }
  thread_mutex_lock(&m);
  done = 1;
  thread_mutex_unlock(&m);
}

static void
consumer(void *arg)
{
  int id = (int)(uint64)arg;
  for(;;){
    thread_mutex_lock(&m);
    if(count == 0){
      int finished = done;
      thread_mutex_unlock(&m);
      if(finished)
        break;
      thread_yield();
      continue;
    }
    int val = buffer[tail];
    tail = (tail + 1) % BUF_SIZE;
    count--;
    seen[val]++;
    consumed_by[id]++;
    printf("consumer %d: got %d (count=%d)\n", id, val, count);
    thread_mutex_unlock(&m);
    thread_yield();
  }
}

int
main(int argc, char *argv[])
{
  int tids[1 + NCONSUMERS];

  thread_init();
  thread_mutex_init(&m);

  tids[0] = thread_create(producer, 0);
  for(int i = 1; i <= NCONSUMERS; i++)
    tids[i] = thread_create(consumer, (void *)(uint64)i);

  for(int i = 0; i < 1 + NCONSUMERS; i++){
    if(tids[i] < 0){
      printf("prodcons: thread_create failed\n");
      exit(1);
    }
  }
  for(int i = 0; i < 1 + NCONSUMERS; i++)
    thread_join(tids[i]);

  int ok = 1;
  for(int i = 1; i <= TOTAL_ITEMS; i++){
    if(seen[i] != 1){
      printf("ERROR: item %d consumed %d times\n", i, seen[i]);
      ok = 0;
    }
  }
  printf("consumer 1 took %d, consumer 2 took %d items\n",
         consumed_by[1], consumed_by[2]);
  printf(ok ? "prodcons: OK, no lost or duplicated items\n"
            : "prodcons: FAILED\n");
  exit(ok ? 0 : 1);
}
