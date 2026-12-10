# Validation performed — 25 October 2026

## Environment

- Exact MIT xv6-rev7 base, x86 target.
- Linux x86-64 container, GCC 13.3, GNU binutils 2.42, QEMU 8.2.2.
- 512 MiB virtual RAM; primary comparisons use one virtual CPU.
- This is an actual emulator run, not a simulated scheduling spreadsheet.
- Windows/WSL installation was not executed here; provided commands target Ubuntu
  on an x86-64 Windows machine. Doxygen configuration is supplied but HTML
  generation was not tested in this environment.

## Completed checks

- All LOTTERY/RR/PRIORITY kernel and user builds succeeded with -Werror.
- Host range checks passed for six limits including 64 * INT_MAX.
- 600,000 three-way draws produced 200036 / 200060 / 199904 samples.
- Seed reproducibility check passed.
- QEMU API checks passed in each configuration: default/inherited tickets,
  setter validation, invalid pointers including guard page, unchanged parent,
  process cleanup, zeroed unused slots, dispatch counting, INT_MAX acceptance,
  and a workload with more than 2^32 total runnable tickets.
- Equal-worker and weighted-worker experiments passed in RR and PRIORITY and
  LOTTERY with seeds 1, 2, and 3. Each single-CPU window lasted 1000 timer ticks.
- A two-CPU LOTTERY smoke run used two 200-tick windows; it checks liveness and
  APIs without asserting the single-CPU proportional-share formula.
- Python harness syntax and git whitespace checks passed.
- The delivery patch was checked against the exact pristine upstream tag.

## Measured weighted-worker dispatch shares (10 / 20 / 30)

| Policy | Seed | Worker A | Worker B | Worker C |
|---|---:|---:|---:|---:|
| RR | 1 | 33.33% | 33.33% | 33.33% |
| PRIORITY | 1 | 0.00% | 0.00% | 100.00% |
| LOTTERY | 1 | 16.40% | 34.00% | 49.60% |
| LOTTERY | 2 | 16.10% | 34.80% | 49.10% |
| LOTTERY | 3 | 14.12% | 37.07% | 48.79% |

Expected lottery shares: 16.67%, 33.33%, 50%. Expected RR: equal thirds.
Expected strict priority: 0%, 0%, 100% while all three workers remain runnable.
The three lottery seeds demonstrate finite-sample variation; they do not prove
fairness for all seeds or eliminate starvation risk. The statistical check uses
an intentionally broad 7-percentage-point tolerance over 1000 ticks.

`pstat.ticks` counts dispatches, not elapsed CPU time. Values are normalized over
only these three workers, excluding the controller, shell, and other processes.
CPU-bound workers normally consume similar timer-delimited slices, making this
a useful CPU-share proxy. I/O-bound tasks need actual CPU-time accounting for
that interpretation. The controller can wake on each timer tick to recheck its
sleep interval; its short kernel executions are excluded from worker shares.

See `validation/*.log` for serial transcripts (line endings and trailing
spaces normalized) and `validation/*.csv` for data.
Repeated boots with the same seed can still differ because device/host timing
changes when processes are runnable and how many random numbers are consumed.

## Limits

The private MP2 suite was not available and was not run. These results do not
claim a course score. The original full xv6 usertests suite was not run. The
project retains a teaching kernel's limitations and is not production software.
No hard deadline or bounded wait guarantee is provided. No adaptive ticket
allocation, ticket transfer, or priority aging is implemented.
