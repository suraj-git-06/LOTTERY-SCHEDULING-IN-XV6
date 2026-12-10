# Lottery scheduling in xv6-rev7 (x86)

A complete teaching project based on MIT's exact `xv6-rev7` tag,
commit `2ae8392a5c203a7b1bc5b8bff5eabc8b5eab8972`.
The full operating-system source and original `LICENSE`/`README` are retained.
This is **x86 rev7**, not xv6-riscv. New implementation prepared with AI assistance;
review and understand it before presenting it as your project.

## Features

- Default one ticket; children inherit tickets; `exec()` preserves them.
- `settickets(int)` accepts every positive signed int (1..2147483647), returns
  0 on success and -1 on invalid arguments, leaving settings unchanged on failure.
- A 64-bit runnable-ticket total, one accepted random winner in `[0,total)`,
  cumulative selection, and a fresh lottery after each dispatch.
- SplitMix64 plus rejection sampling; no modulo bias from range conversion.
- Global `ptable.lock` protects ticket updates, selection, RNG state, and counters.
- Exact MP2 `struct pstat` layout and `getpinfo(struct pstat *)`; NULL, kernel,
  partial-range, and guard-page pointers rejected.
- `pstat.ticks` counts **dispatches** (times selected), not elapsed timer ticks.
  Counter saturates at INT_MAX. Unused snapshot slots are zero; sleeping and
  zombie processes remain in use until their process-table slot is freed.
- `ps`, Ctrl-P debugging, `schedcheck`, and a three-worker `lotterytest`.
- Build-time LOTTERY, RR, and strict PRIORITY policies. Higher numeric priority
  wins; equal priorities rotate. `setpriority(1..100)` is an optional extra API.
- Automated QEMU checks, CSV experiment output, Doxygen configuration, and
  implementation/requirements/GitHub guides.

## Windows PowerShell -> Ubuntu -> build

In Windows PowerShell:

```powershell
wsl --list --verbose
wsl -d Ubuntu
```

Use the Ubuntu distribution name actually shown by the first command.
In Ubuntu, keep this source directory under your Linux home, not `/mnt/c`:

```bash
sudo apt update
sudo apt install build-essential binutils git perl qemu-system-x86 python3 unzip
cd ~/xv6-lottery-rev7
make SCHED=LOTTERY SEED=1
make SCHED=LOTTERY SEED=1 CPUS=1 qemu-nox
```

The supplied archive contains this entire source folder. Unzip it into `$HOME`
first, or apply the accompanying patch to a fresh rev7 checkout as explained in
[the GitHub guide](docs/GITHUB.md). Your existing work need not be overwritten.

Host requirements: x86-64 Linux/WSL, GCC able to emit `-m32` freestanding code,
GNU binutils, Make, Perl, and QEMU's x86 system emulator. `mkfs` is deliberately
built as a native host program, so 32-bit host libc is not needed for it.
On ARM hosts use an appropriate x86 cross-toolchain; these instructions target
Windows/WSL on x86-64. No Linux or Windows kernel is replaced.

At the xv6 `$` prompt:

```text
schedcheck
ps
lotterytest 1000 10 20 30
```

`1000` is the measurement duration in xv6 global timer ticks, typically about
10 seconds in QEMU (not a guarantee). Workers use 10/20/30 tickets. Expected
worker dispatch shares in lottery mode are 16.67%, 33.33%, and 50%.
Printed `actual_bp` / `expected_bp` are basis points: 100 bp = 1%.
`lotterytest 10000 10 20 30` gives a longer sample.
`Ctrl-A`, release, then `X` exits QEMU; Ctrl-P prints process information.
Do not enter Ubuntu installation/build commands inside xv6's shell.

## Compare policies

Exit QEMU before rebuilding its disk images.

```bash
make SCHED=RR CPUS=1 qemu-nox
make SCHED=PRIORITY CPUS=1 qemu-nox
make SCHED=LOTTERY SEED=2 CPUS=1 qemu-nox
```

Run `lotterytest 1000 10 20 30` in each boot. In PRIORITY mode the worker values
also set priorities. RR should give roughly equal shares. Strict priority should
mostly run priority 30 while all workers are runnable; lower priorities can
starve. LOTTERY should approach ticket proportions. Startup transitions may
produce a few dispatches for lower-priority workers. This is intentionally a
simple static-priority baseline, without aging.

A build-configuration stamp automatically rebuilds objects after policy/seed
changes. The image's boot banner identifies its actual compiled policy.

## Automated validation

Run in Ubuntu, outside xv6:

```bash
make check-host
python3 tests/run_qemu.py --policy LOTTERY --seed 1
python3 tests/compare.py
```

The comparison script runs RR and PRIORITY once and LOTTERY with seeds 1, 2, 3.
Build logs, serial logs, and measurements go to `results/`. `QEMU` may be set to
a custom emulator executable. The tests use only Python's standard library.
A broader multicore smoke test is available:

```bash
python3 tests/run_qemu.py --policy LOTTERY --cpus 2
```

Only single-core runs assert proportional shares: multiprocessor saturation
changes the simple one-CPU expectation. The course's `make test-mp2` suite is
not bundled and has not been run. Our scripts are independent tests, not a claim
of a grade or compatibility with unseen tests. See [validation](docs/VALIDATION.md).

## Learn the code

Read [implementation and requirements](docs/IMPLEMENTATION.md) first.
Then inspect `proc.h`, `proc.c`, `sysproc.c`, `lottery.c`, and `lotterytest.c`.
Open the source in VS Code from Ubuntu using `code .` with the WSL extension.

```bash
sudo apt install doxygen graphviz
make docs
explorer.exe "$(wslpath -w docs/doxygen/html/index.html)"
```

Doxygen provides C/header navigation and inferred call graphs; assembly and
context-switch behavior still require reading the source and xv6 commentary.
Generated HTML and build outputs are ignored by Git; the configuration is tracked.

## Sources and scope

See [source assessment and attribution](docs/SOURCES.md). This project uses the
MP2 requirements as a reference and includes the original project's RR/priority
comparison objective. It does not use a course invitation, impersonate a student,
or fill in an AUTHOR pledge. If submitting to a course, use its provided base,
tests, and instructions. This archive has not been published to your GitHub.
