# Sources, selected ideas, and attribution

## Base source

- MIT xv6-public, tag xv6-rev7:
  https://github.com/mit-pdos/xv6-public/tree/xv6-rev7
- Exact base commit: 2ae8392a5c203a7b1bc5b8bff5eabc8b5eab8972.
- Preserve the supplied MIT LICENSE and upstream README. The new project README
  explains the additions rather than claiming authorship of xv6 itself.

## User-provided references

1. MP2 specification: https://moss.cs.iit.edu/cs450/mp2-xv6.html
   Adopted: one default ticket, inherited tickets, settickets, exact pstat ABI,
   getpinfo, argument validation. This project does not include its private tests.
2. https://github.com/justine-george/Lottery-Scheduling-XV6
   Studied: separation of kernel selection, ticket API, and user-level statistics.
   Avoided: inclusive random upper bound paired with an extra first-process
   outcome; counting only yield calls; stale inuse tracking.
3. https://github.com/human37/xv6-lottery-scheduler
   Adopted concept: selectable scheduler policies for comparison.
   Avoided: a new eligibility draw for each candidate, null process lock access,
   and unprotected multicore ticket/RNG state. Its code is RISC-V, not this base.
4. https://github.com/avaiyang/xv6-lottery-scheduling
   Studied: simple two-pass runnable-ticket accounting and restarting after a
   successful dispatch. Avoided: inclusive-bound error, missing inheritance,
   invalid ticket acceptance, missing source files/statistics.
5. OSTEP proportional-share scheduling chapter:
   https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-sched-lottery.pdf
   Conceptual background: ticket weights and long-run probabilistic shares.

The scheduler, API wrappers, user programs, and test harness here were written
for this rev7 project; they are not a copied repository submission. Reviewed
third-party projects were references, not certifications of correctness.

## PRNG

The SplitMix64 state transition in lottery.c is adapted from Sebastiano Vigna's
public-domain source: https://prng.di.unimi.it/splitmix64.c . Its original notice
is preserved in docs/SPLITMIX64-LICENSE.txt. The bounded-range rejection code is
part of this implementation. No LGPL MT19937 source from the example repos was
incorporated.
