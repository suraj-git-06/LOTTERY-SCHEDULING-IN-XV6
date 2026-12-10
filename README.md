# Lottery Scheduling in xv6

An enhanced implementation of the **MIT xv6 Operating System (x86)** featuring three CPU scheduling algorithms: Lottery Scheduling, Round Robin Scheduling, and Priority Scheduling.

This project explores how operating systems allocate CPU time among competing processes using different scheduling strategies, with kernel-level modifications, custom system calls, and user-space testing programs.

## 🚀 Features

- **Lottery Scheduling:** Probabilistic CPU allocation based on process ticket counts.
- **Round Robin Scheduling:** Traditional time-sharing scheduling.
- **Priority Scheduling:** Higher-priority processes receive preference, with rotation among equal priorities.
- **Custom System Calls:** Added system calls for ticket allocation, process statistics, and priority management.
- **Process Statistics:** Track process IDs, ticket counts, and scheduling dispatch counts.
- **Ticket Inheritance:** Child processes inherit scheduling tickets from their parent.
- **Random Number Generation:** SplitMix64 with rejection sampling for unbiased lottery selection.
- **Testing Utilities:** Custom programs to test and compare scheduling behavior.

## 🧠 Scheduling Algorithms

### 1. Lottery Scheduling
Each runnable process receives a number of tickets. The scheduler selects a winner randomly, with the probability of selection proportional to its ticket allocation.

For example:

| Process | Tickets | Expected Share |
|---|---:|---:|
| Process A | 10 | 16.67% |
| Process B | 20 | 33.33% |
| Process C | 30 | 50% |

### 2. Round Robin Scheduling
Processes are selected in the traditional round-robin order, providing approximately equal scheduling opportunities for continuously runnable CPU-bound processes.

### 3. Priority Scheduling
The process with the highest numeric priority is selected. Processes with equal priorities are rotated to provide fairness among ties.

## ⚙️ Custom System Calls

| System Call | Description |
|---|---|
| `settickets(int n)` | Set the calling process's lottery ticket count |
| `getpinfo(struct pstat *p)` | Retrieve process scheduling statistics |
| `setpriority(int p)` | Set the calling process's priority |

Ticket values must be positive. Priority values range from 1 to 100.

## 🛠️ Technology Stack

- C
- x86 Assembly
- MIT xv6-rev7
- Linux / Ubuntu (WSL)
- QEMU
- GCC
- GNU Make
- Python 3

## 📂 Project Structure

```text
LOTTERY-SCHEDULING-IN-XV6/
│
├── xv6-lottery-rev7/
│   ├── proc.c
│   ├── proc.h
│   ├── lottery.c
│   ├── lottery.h
│   ├── sysproc.c
│   ├── syscall.c
│   ├── syscall.h
│   ├── pstat.h
│   ├── lotterytest.c
│   ├── schedcheck.c
│   ├── ps.c
│   ├── Makefile
│   │
│   ├── tests/
│   ├── docs/
│   └── README.md
│
└── README.md
```

## ▶️ Build and Run

### Requirements

- Ubuntu or Ubuntu on WSL
- GCC and GNU binutils
- QEMU x86 emulator
- Make
- Perl
- Python 3

Install dependencies:

```bash
sudo apt update
sudo apt install build-essential binutils git perl qemu-system-x86 python3
```

Navigate to the xv6 source directory:

```bash
cd xv6-lottery-rev7
```

Build the kernel:

```bash
make SCHED=LOTTERY SEED=1
```

Run xv6 using QEMU:

```bash
make SCHED=LOTTERY SEED=1 CPUS=1 qemu-nox
```

## 🧪 Testing

At the xv6 shell prompt, execute:

```bash
schedcheck
```

Display process scheduling information:

```bash
ps
```

Run the lottery scheduling experiment:

```bash
lotterytest 1000 10 20 30
```

The experiment compares the observed scheduling shares of three CPU-bound processes against their expected ticket proportions.

### Compare Scheduling Algorithms

Exit QEMU before rebuilding with another scheduling policy.

**Round Robin:**

```bash
make SCHED=RR CPUS=1 qemu-nox
```

**Priority Scheduling:**

```bash
make SCHED=PRIORITY CPUS=1 qemu-nox
```

**Lottery Scheduling:**

```bash
make SCHED=LOTTERY SEED=1 CPUS=1 qemu-nox
```

## 📊 Experimental Results

Measured weighted-worker dispatch shares for ticket allocations of 10, 20, and 30:

| Scheduling Policy | Worker A | Worker B | Worker C |
|---|---:|---:|---:|
| Round Robin | 33.33% | 33.33% | 33.33% |
| Priority | 0.00% | 0.00% | 100.00% |
| Lottery (Seed 1) | 16.40% | 34.00% | 49.60% |
| Lottery (Seed 2) | 16.10% | 34.80% | 49.10% |
| Lottery (Seed 3) | 14.12% | 37.07% | 48.79% |

These results demonstrate the difference between equal-share scheduling, strict priority scheduling, and probabilistic proportional-share scheduling.

*Note: The measurements represent process dispatch shares, not direct CPU-time measurements. Lottery results naturally vary between runs.*

## 📚 Documentation

Additional project documentation is available in the `xv6-lottery-rev7/docs/` directory:

- `IMPLEMENTATION.md` – Kernel implementation and design.
- `VALIDATION.md` – Testing methodology and measured results.
- `SOURCES.md` – References and attribution.
- `GITHUB.md` – Repository publishing guidance.

## 🎯 Learning Outcomes

- Understanding process scheduling in operating systems.
- Implementing CPU scheduling algorithms inside a teaching kernel.
- Working with system calls and kernel-level process management.
- Understanding proportional-share scheduling.
- Measuring and comparing scheduling performance.
- Using QEMU to build and test operating-system modifications.

## ⚠️ Limitations

- This is an educational operating-system project, not production software.
- Lottery scheduling does not guarantee a fixed waiting time.
- Strict priority scheduling can starve lower-priority processes.
- Scheduling-share comparisons are primarily validated on a single CPU.
- The original course-specific MP2 test suite was not available or executed.

## 📖 References and Credits

- [MIT xv6-public](https://github.com/mit-pdos/xv6-public)
- [Operating Systems: Three Easy Pieces – Lottery Scheduling](https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-sched-lottery.pdf)
- [MIT xv6 MP2 Specification](https://moss.cs.iit.edu/cs450/mp2-xv6.html)

The original MIT xv6 license and attribution are retained in the source tree. See `docs/SOURCES.md` for additional references.

---

**Project:** Lottery Scheduling in xv6  
**Platform:** MIT xv6-rev7 (x86)
