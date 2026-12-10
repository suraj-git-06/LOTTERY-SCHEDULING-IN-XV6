# Requirements and implementation guide

## Accepted design

The baseline is MIT xv6-public rev7, commit
`2ae8392a5c203a7b1bc5b8bff5eabc8b5eab8972`. All implementation operates in this
teaching kernel inside QEMU. WSL builds it and runs the emulator.

| Requirement | Implementation | Verification |
|---|---|---|
| Default one ticket | allocproc initializes tickets=1 | schedcheck |
| Inherit on fork | Copy before publishing RUNNABLE | parent/child pipe test |
| Positive ticket setter | settickets, syscall 22 | valid, zero, negative, INT_MAX |
| Exactly one accepted winner | lottery_below and cumulative subtraction | kernel experiments |
| Runnable-only lottery | First and second pass under ptable.lock | code review + CPU-bound run |
| Overflow-safe totals | unsigned long long | three INT_MAX workers |
| Unbiased range conversion | bitmask and rejection | host range/distribution tests |
| Exact pstat layout | pstat.h, four int arrays in required order | compiled clients |
| Process snapshot syscall | getpinfo, syscall 23 | populated + zero unused slots |
| Invalid pointer rejection | extent and every-page validation | NULL, wrap, kernel, guard, partial |
| Per-process selection count | increment immediately before swtch | statistics output |
| RR comparison | original traversal with same instrumentation | equal/unequal workers |
| Priority comparison | highest priority; rotate ties | equal/unequal workers |
| Reproducible configuration | build-time seed + config stamp | mode/seed boots |
| Share behavior | simultaneous CPU-bound measurement window | CSV results |

## Modified and new files

| File | Responsibility |
|---|---|
| proc.h | tickets, sched_count, priority fields |
| proc.c | lifecycle initialization/inheritance, three scheduler policies, locking, statistics, setters |
| lottery.c / lottery.h | 64-bit PRNG and bounded random selection |
| schedpolicy.h | policy constants, seed, defaults, priority bounds |
| pstat.h | exact MP2 snapshot ABI; ticks is dispatch count |
| sysproc.c | validate syscall arguments and destination pages |
| syscall.h / syscall.c | numbers 22/23/24 and dispatch table |
| defs.h | kernel prototypes |
| user.h / usys.S | user API declarations and assembly syscall stubs |
| ps.c | show snapshot from user space |
| lotterytest.c | barrier-synchronized workers, fixed measurement window, shares |
| schedcheck.c | API, inheritance, memory-validation, slot cleanup, large-total checks |
| Makefile | select modes/seeds, modern x86 QEMU, native mkfs, new programs, test/docs targets |
| sh.c | accurate noreturn annotation for modern GCC |
| kernel.ld | explicit physical load addresses for modern GNU ld |
| tests/ | host RNG checks, QEMU runner, comparison batch |
| Doxyfile.xv6 | browsable HTML documentation configuration |

## Process lifecycle

1. `allocproc()` reserves an UNUSED slot while holding ptable.lock and initializes
   ticket count 1, dispatch count 0, priority 1.
2. `fork()` copies the parent's ticket and priority values before publishing the
   child as RUNNABLE. It does not copy dispatch history.
3. `settickets(n)` changes only the caller, under the same lock. A failed call
   leaves the old allocation unchanged. A child can change its own allocation.
4. `exec()` replaces the program image without creating a new process, so it
   preserves scheduling settings and accumulated dispatches.
5. Exited processes are ZOMBIE until wait() frees their slot. They appear in
   snapshots but cannot win a lottery. Reuse reinitializes the new process.

Tickets are copied on fork, not split. They are experimental weights, not secure
per-user resource budgets: a program can increase its own tickets and fork more
processes. Privilege checks, per-user budgets, ticket transfer, and currencies
are outside this teaching implementation.

## One scheduling decision

With ptable.lock held:

1. Add tickets of RUNNABLE processes to a 64-bit total T.
2. If T=0, release the lock and retry with interrupts enabled. Preserve rev7's
   idle polling rather than introduce a new wakeup protocol.
3. Obtain one accepted random integer r in [0,T).
4. Scan RUNNABLE processes in table order. If r < p->tickets, choose p;
   otherwise subtract p->tickets and continue.
5. Set current process, switch user address space, set RUNNING, increment its
   dispatch counter, then swtch into it.
6. The process follows xv6's existing lock handoff: it releases ptable.lock
   after the switch and reacquires it before switching back. The scheduler
   restores the kernel address space, releases the lock, and starts a new draw.

Example: weights 10/20/30 correspond to ranges 0..9, 10..29, 30..59. Winner 37
selects the third process. A range is recomputed each decision; individual
physical ticket objects are never allocated. Blocked and already-running
processes have no range in that draw. Complexity is O(NPROC) per lottery and
constant extra scheduler storage.

## Randomness and bounds

A SplitMix64 state is initialized once with SEED (default 1), then advanced only
under ptable.lock. Given limit T, form a mask for the next power-of-two range,
mask a random 64-bit result, and reject values >=T. No 64-bit division library
helper is required by the 32-bit freestanding kernel. No ticket endpoint is
counted twice. Internal rejection retries yield one accepted winning ticket.

All positive int ticket counts are accepted. With NPROC=64, the largest total
is 64 * 2147483647 = 137438953408, which fits comfortably in 64 bits.
This PRNG is for simulation/scheduling experiments, not cryptographic security.
A fixed seed reproduces the RNG stream, but exact end-to-end schedules can still
vary with emulated interrupts, timing, and runnable-set changes.

## getpinfo and safety

The supplied pstat ABI is unchanged. Kernel getpinfo makes a zero-initialized
1024-byte snapshot (with NPROC=64) under ptable.lock, then copyout copies it into
the caller's memory after unlocking. inuse is derived from state != UNUSED;
it is not a sticky flag set once on a win. Every slot has corresponding array
indices for inuse, tickets, pid, ticks.

sys_getpinfo validates an extracted address: nonzero, wholly inside proc->sz,
and user-accessible on every covered page (including rejection of the protected
stack guard). Subtraction is used for extent checks to avoid wrapping addition.
The kernel returns -1 on failure. Plain integer argument setters also check
argument extraction, not just the final value.

## What is measured

pstat.ticks is the number of dispatches, matching MP2's wording 'chosen to run'.
It is not global uptime, actual elapsed CPU nanoseconds, or a count only of
calls to yield(). We increment it at selection, including runs that block or
exit before a timer tick. It saturates at INT_MAX; very long saturated runs
must be restarted to measure deltas. Some course tests may define ticks as
charged timer ticks instead; inspect your actual supplied tests before adapting.

lotterytest creates three workers and waits for readiness. Workers receive
settings and block on a pipe start gate. The parent snapshots counters, releases
the gate, sleeps for the requested measurement window, and snapshots again.
Workers do volatile arithmetic without printing or syscalls in their hot loop.
The parent then kills and reaps all workers. Statistics are differences for
those PIDs only, not since-boot counts of all processes. Gate-release transitions
and final timer boundaries can contribute a few extra dispatches.

Expected lottery share = worker tickets / sum(worker tickets), while all workers
are continuously runnable. Observed share = worker dispatch delta / sum(worker
dispatch deltas). For these CPU-bound workers on one CPU with comparable quanta,
this is a proxy for CPU-time share. It is not an exact CPU-time measurement.

Short-run variance is normal. Under an ideal independent lottery with stable
probability p and n decisions, the count standard deviation is sqrt(n*p*(1-p)).
No deterministic maximum waiting time is guaranteed. Repeat multiple seeds and
longer windows instead of expecting exact ratios or claiming starvation is
impossible.

## Comparisons

- RR: original rev7 scan of all runnable slots. Equal CPU-bound workers should
  obtain roughly equal shares, regardless of ticket allocation.
- LOTTERY: relative allocation is probabilistic; low-ticket processes retain a
  nonzero chance. No hard real-time deadline guarantees.
- PRIORITY: largest priority wins, rotating among ties. Lower priorities can
  starve while a higher-priority task remains runnable. No aging is included.

setpriority accepts 1..100, returns 0/-1, affects only the caller, and is inherited
by children. It is independent of tickets. Only the comparison test maps its
worker arguments to both fields in PRIORITY mode. The controller has priority
100 so it can stop the experiment even when workers would starve normal tasks.

Default CPUS=1 is intentional. Global locking makes selection and updates safe
across CPUs, but simple single-CPU expected shares do not transfer directly to
multicore saturation (a single process cannot run on two CPUs simultaneously).
The automated multicore run checks liveness/APIs without asserting those shares.

## Build notes

The host mkfs utility is compiled natively; the kernel and xv6 user programs
remain freestanding 32-bit x86. The shell's recursive dispatcher is correctly
annotated noreturn rather than disabling all compiler warnings. Raw disk formats
are explicitly specified to QEMU. A configuration stamp invalidates objects when
policy or seed changes. Existing xv6 linker warnings about RWX segments and old
assembly stack annotations can remain; they are not test failures.

Modern GNU ld can assign incorrect physical load addresses to rev7's later
sections. kernel.ld explicitly maps every allocated section to its virtual
address minus KERNBASE (0x80000000). This preserves the x86 memory layout.
QEMU uses 512 MiB: rev7 initializes physical memory up to PHYSTOP (224 MiB),
so a smaller 128 MiB virtual machine is insufficient without changing PHYSTOP.
Priority tie rotation maintains a separate cursor for each priority so a
high-priority controller waking up does not repeatedly favor the first worker.
