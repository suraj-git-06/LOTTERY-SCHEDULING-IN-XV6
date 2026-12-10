#include <stdio.h>
#include <stdlib.h>
#include "lottery.h"
static void require(int ok, const char *s) { if(!ok){ fprintf(stderr,"FAIL %s\n",s); exit(1); } }
int main(void)
{
  const ticket_total_t limits[] = {1,2,3,60,2147483647ULL,137438953408ULL};
  unsigned long bins[3] = {0,0,0};
  unsigned i,j;
  lottery_seed(1);
  for(i=0;i<sizeof(limits)/sizeof(limits[0]);i++)
    for(j=0;j<100000;j++) require(lottery_below(limits[i]) < limits[i], "range");
  lottery_seed(1);
  for(i=0;i<600000;i++) bins[lottery_below(3)]++;
  for(i=0;i<3;i++) require(bins[i]>196000 && bins[i]<204000, "three-bin distribution");
  lottery_seed(42); ticket_total_t first=lottery_below(137438953408ULL);
  lottery_seed(42); require(first==lottery_below(137438953408ULL), "seed reproducibility");
  printf("HOST RNG PASS bins=%lu,%lu,%lu\n",bins[0],bins[1],bins[2]);
  return 0;
}
