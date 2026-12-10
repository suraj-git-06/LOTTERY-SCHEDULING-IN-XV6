#ifndef XV6_LOTTERY_H
#define XV6_LOTTERY_H
// 64 * INT_MAX exceeds 32 bits. No 64-bit division is required.
typedef unsigned long long ticket_total_t;
void lottery_seed(ticket_total_t seed);
ticket_total_t lottery_below(ticket_total_t limit);
#endif
