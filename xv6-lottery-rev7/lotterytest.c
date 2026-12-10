#include "types.h"
#include "user.h"
#include "pstat.h"
#include "schedpolicy.h"
// Three workers remain CPU-bound throughout the same measurement window.
static struct pstat before, after;
static int pid[3];
static int weights[3] = {10, 20, 30};

static int count(struct pstat *s, int id)
{
  int i;
  for(i = 0; i < NPROC; i++)
    if(s->inuse[i] && s->pid[i] == id)
      return s->ticks[i];
  return -1;
}

static void cleanup(void)
{
  int i;
  for(i = 0; i < 3; i++)
    if(pid[i] > 0) kill(pid[i]);
  while(wait() >= 0) ;
}

static void fail(void)
{
  printf(2, "lotterytest: setup/statistics failed\n");
  cleanup();
  exit();
}

int main(int argc, char **argv)
{
  int duration = 1000, ready[2], start[2], i, n, sum = 0;
  int delta[3], total = 0, expected, actual;
  char c = 'x';
  volatile uint work = 1;
  if(argc != 1 && argc != 2 && argc != 5){
    printf(2, "usage: lotterytest [timer_ticks [ticketsA ticketsB ticketsC]]\n");
    exit();
  }
  if(argc >= 2) duration = atoi(argv[1]);
  if(argc == 5)
    for(i = 0; i < 3; i++) weights[i] = atoi(argv[i+2]);
  if(duration < 10 || duration > 100000){
    printf(2, "duration must be 10..100000 timer ticks\n");
    exit();
  }
  for(i = 0; i < 3; i++){
    if(weights[i] < 1 || weights[i] > 100000
#if SCHED_POLICY == SCHED_PRIORITY
       || weights[i] > MAX_PRIORITY
#endif
    ){
      printf(2, "invalid worker weight (priority mode accepts 1..100)\n");
      exit();
    }
    sum += weights[i];
  }
  // Controller sleeps during measurement. High weight/priority makes stopping
  // prompt when it wakes, including under strict priority scheduling.
  if(settickets(1000000) < 0 || setpriority(MAX_PRIORITY) < 0)
    fail();
  if(pipe(ready) < 0 || pipe(start) < 0) fail();
  for(i = 0; i < 3; i++){
    pid[i] = fork();
    if(pid[i] < 0) fail();
    if(pid[i] == 0){
      close(ready[0]); close(start[1]);
      if(settickets(weights[i]) < 0) exit();
#if SCHED_POLICY == SCHED_PRIORITY
      if(setpriority(weights[i]) < 0) exit();
#endif
      if(write(ready[1], &c, 1) != 1) exit();
      close(ready[1]);
      if(read(start[0], &c, 1) != 1) exit();
      close(start[0]);
      for(;;) work = work * 1664525U + 1013904223U;
    }
  }
  close(ready[1]); close(start[0]);
  for(i = 0; i < 3; i++)
    if(read(ready[0], &c, 1) != 1) fail();
  close(ready[0]);
  sleep(5); // Allow all children to block at the start gate.
  if(getpinfo(&before) < 0) fail();
  for(i = 0; i < 3; i++)
    if(write(start[1], &c, 1) != 1) fail();
  close(start[1]);
  sleep(duration);
  if(getpinfo(&after) < 0) fail();
  for(i = 0; i < 3; i++){
    n = count(&before, pid[i]);
    if(n < 0 || count(&after, pid[i]) < n) fail();
    delta[i] = count(&after, pid[i]) - n;
    total += delta[i];
  }
  cleanup();
  if(total == 0) fail();
  printf(1, "policy=" SCHED_NAME " duration_ticks=%d worker_dispatches=%d\n", duration, total);
  for(i = 0; i < 3; i++){
#if SCHED_POLICY == SCHED_LOTTERY
    expected = weights[i] * 10000 / sum;
#elif SCHED_POLICY == SCHED_RR
    expected = 10000 / 3;
#else
    int j, max = 0, ties = 0;
    for(j = 0; j < 3; j++) if(weights[j] > max) max = weights[j];
    for(j = 0; j < 3; j++) if(weights[j] == max) ties++;
    expected = weights[i] == max ? 10000 / ties : 0;
#endif
    actual = delta[i] * 10000 / total;
    printf(1, "RESULT policy=" SCHED_NAME " pid=%d tickets=%d dispatches=%d actual_bp=%d expected_bp=%d\n",
           pid[i], weights[i], delta[i], actual, expected);
  }
  printf(1, "100 basis points = 1 percent; shares exclude controller/shell.\n");
  exit();
}
