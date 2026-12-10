# Start here: xv6-rev7 lottery scheduling

This package contains:

- `xv6-lottery-rev7/`: complete source, original MIT license, new implementation,
  test programs, requirements/design notes, and measured validation results.
- `lottery-rev7.patch`: all changes against MIT's exact xv6-rev7 tag.

## 1. Open Ubuntu

In Windows PowerShell, run `wsl --list --verbose`, then `wsl -d Ubuntu`.
Use the Ubuntu distribution name shown on your machine.

## 2. Extract into your Linux home

If you saved the ZIP in Windows Downloads, use its actual Windows username/path:

```bash
sudo apt update
sudo apt install build-essential binutils git perl qemu-system-x86 python3 unzip
unzip /mnt/c/Users/YOUR-WINDOWS-USER/Downloads/xv6-lottery-project.zip -d ~/lottery-project
cd ~/lottery-project/xv6-lottery-rev7
```

Replace YOUR-WINDOWS-USER; do not type that placeholder literally. Use a new
extraction folder so you keep your existing `~/xv6-public` work.

## 3. Build and boot

```bash
make check-host
make SCHED=LOTTERY SEED=1 CPUS=1 qemu-nox
```

At the xv6 `$` prompt:

```text
schedcheck
ps
lotterytest 1000 10 20 30
```

The three workers should approach 16.67%, 33.33%, and 50% of worker dispatches.
Results are printed in basis points: 1667 means 16.67%. Short runs vary.
Exit QEMU by pressing Ctrl-A, releasing the keys, and pressing X.

## 4. Understand and compare

Read `xv6-lottery-rev7/README.md` and then:

1. `docs/IMPLEMENTATION.md`: requirements, features, file map, algorithm,
   system-call flow, locking, measurement method, and limitations.
2. `docs/SOURCES.md`: which ideas were selected from your references and why.
3. `docs/VALIDATION.md`: actual test results and what was not verified.
4. `docs/GITHUB.md`: preserve upstream history and show your changes on GitHub.

From Ubuntu, outside QEMU:

```bash
python3 tests/compare.py
```

This boots round-robin, priority, and lottery configurations and saves CSV and
serial logs in `results/`. It takes a few minutes. Keep CPUS=1 for proportional
share comparisons. `pstat.ticks` records scheduling selections, not CPU timer
ticks; CPU-bound equal-duration slices make dispatch share a useful CPU-share
proxy. It is not a general CPU-time meter for I/O-bound workloads.

## 5. Browse in an IDE or generated HTML

In Ubuntu, run `code .` with VS Code's WSL extension installed. To generate HTML:

```bash
sudo apt install doxygen graphviz
make docs
explorer.exe "$(wslpath -w docs/doxygen/html/index.html)"
```

Start reading `proc.h`, `proc.c`, `lottery.c`, `sysproc.c`, then `lotterytest.c`.
Doxygen HTML is generated locally; this package supplies the configuration.

The project has not been uploaded to your GitHub. Use the included guide when
ready. No files on your Windows/WSL machine were changed by preparing this ZIP.
