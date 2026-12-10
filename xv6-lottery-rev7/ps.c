#include "types.h"
#include "user.h"
#include "pstat.h"
#include "schedpolicy.h"
static struct pstat st;
int main(void)
{
  int i;
  if(getpinfo(&st) < 0){
    printf(2, "ps: getpinfo failed\n");
    exit();
  }
  printf(1, "policy=" SCHED_NAME " (ticks means dispatches)\n");
  printf(1, "PID TICKETS DISPATCHES\n");
  for(i = 0; i < NPROC; i++)
    if(st.inuse[i])
      printf(1, "%d %d %d\n", st.pid[i], st.tickets[i], st.ticks[i]);
  exit();
}
