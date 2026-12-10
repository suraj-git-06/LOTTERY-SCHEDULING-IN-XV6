#include "types.h"
#include "user.h"
#include "pstat.h"
static struct pstat st;
static int failures;

static void check(int ok, char *what)
{
  printf(1, "%s %s\n", ok ? "PASS" : "FAIL", what);
  if(!ok) failures++;
}
static int slot(int id)
{
  int i;
  for(i = 0; i < NPROC; i++) if(st.inuse[i] && st.pid[i] == id) return i;
  return -1;
}
int main(void)
{
  int i, j, id, fd[2], child[3], value, bytes;
  char local;
  check(getpinfo(&st) == 0, "valid stats pointer");
  i = slot(getpid());
  check(i >= 0 && st.tickets[i] == 1, "default one ticket (fresh shell)");
  check(settickets(23) == 0, "set positive tickets");
  check(settickets(0) == -1, "reject zero tickets");
  check(settickets(-5) == -1, "reject negative tickets");
  getpinfo(&st); i = slot(getpid());
  check(i >= 0 && st.tickets[i] == 23, "invalid call preserves tickets");
  check(getpinfo(0) == -1, "reject NULL");
  check(getpinfo((struct pstat*)0xffffffffU) == -1, "reject wrapping pointer");
  check(getpinfo((struct pstat*)0x80000000U) == -1, "reject kernel pointer");
  check(getpinfo((struct pstat*)(sbrk(0)-1)) == -1, "reject partial buffer");
  check(getpinfo((struct pstat*)(((uint)&local & ~4095U)-4096)) == -1,
        "reject stack guard page");
  check(setpriority(0) == -1 && setpriority(101) == -1, "priority validation");
  if(pipe(fd) < 0){ check(0, "pipe setup"); exit(); }
  id = fork();
  if(id == 0){
    close(fd[0]);
    getpinfo(&st); i = slot(getpid());
    value = i >= 0 ? st.tickets[i] : -1;
    write(fd[1], &value, sizeof(value));
    settickets(7);
    close(fd[1]); exit();
  }
  close(fd[1]);
  bytes = read(fd[0], &value, sizeof(value));
  close(fd[0]);
  check(id > 0 && bytes == sizeof(value) && value == 23, "child inherits tickets");
  wait(); getpinfo(&st); i = slot(getpid());
  check(i >= 0 && st.tickets[i] == 23, "child changes do not alter parent");
  check(slot(id) == -1, "reaped child absent");
  check(i >= 0 && st.ticks[i] > 0, "dispatch count recorded");
  j = 1;
  for(i = 0; i < NPROC; i++)
    if(!st.inuse[i] && (st.pid[i] || st.tickets[i] || st.ticks[i])) j = 0;
  check(j, "unused stats slots zeroed");
  check(settickets(0x7fffffff) == 0, "accept INT_MAX tickets");
  // Three CPU-bound children exceed a 32-bit total. Parent retains INT_MAX
  // so it can wake promptly in lottery mode; all priorities remain equal.
  for(i = 0; i < 3; i++){
    child[i] = fork();
    if(child[i] == 0){ volatile uint x = 1; for(;;) x = x * 3 + 1; }
  }
  sleep(20);
  for(i = 0; i < 3; i++) if(child[i] > 0) kill(child[i]);
  while(wait() >= 0) ;
  check(child[0] > 0 && child[1] > 0 && child[2] > 0, "64-bit ticket-total workload completed");
  settickets(1);
  printf(1, "SCHEDCHECK %s failures=%d\n", failures ? "FAIL" : "PASS", failures);
  exit();
}
