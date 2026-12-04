#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "user/uthread.h"

#define BUF_SIZE 4
#define TOTAL_ITEMS 10

static int buffer[BUF_SIZE];
static int head = 0;
static int tail = 0;
static int count = 0;
static int done = 0;

void
producer(void)
{
  for(int i = 1; i <= TOTAL_ITEMS; i++){
    while(count == BUF_SIZE){
      thread_yield();
    }
    buffer[head] = i;
    head = (head + 1) % BUF_SIZE;
    count++;
    printf("producer: produced %d (count=%d)\n", i, count);
    thread_yield();
  }
  done = 1;
  thread_exit();
}

void
consumer(void)
{
  int consumed = 0;
  while(consumed < TOTAL_ITEMS){
    while(count == 0 && !done){
      thread_yield();
    }
    if(count > 0){
      int val = buffer[tail];
      tail = (tail + 1) % BUF_SIZE;
      count--;
      consumed++;
      printf("consumer: consumed %d (count=%d)\n", val, count);
    }
    thread_yield();
  }
  thread_exit();
}

int
main(int argc, char *argv[])
{
  thread_init();
  thread_create(producer);
  thread_create(consumer);
  thread_exit();
  return 0;
}