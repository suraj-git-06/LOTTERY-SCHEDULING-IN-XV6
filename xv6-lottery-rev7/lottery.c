#include "lottery.h"
// SplitMix64 by Sebastiano Vigna (public domain / CC0).
// https://prng.di.unimi.it/splitmix64.c
// Seed once at boot; serialize subsequent calls with ptable.lock.
static ticket_total_t state;

void
lottery_seed(ticket_total_t seed)
{
  state = seed;
}

static ticket_total_t
next64(void)
{
  ticket_total_t z = (state += 0x9e3779b97f4a7c15ULL);
  z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
  z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
  return z ^ (z >> 31);
}

// Uniform range reduction: reject candidates outside [0, limit).
// Internal RNG retries produce ONE accepted lottery winner.
ticket_total_t
lottery_below(ticket_total_t limit)
{
  ticket_total_t mask, value;
  if(limit == 0)
    return 0; // Scheduler does not draw when there is no runnable work.
  mask = limit - 1;
  mask |= mask >> 1;
  mask |= mask >> 2;
  mask |= mask >> 4;
  mask |= mask >> 8;
  mask |= mask >> 16;
  mask |= mask >> 32;
  do {
    value = next64() & mask;
  } while(value >= limit);
  return value;
}
