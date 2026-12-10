# Put the complete project on your GitHub

Keep the full source tree and original LICENSE. Show your contribution through
commits, this README, test evidence, and the diff from xv6-rev7. Do not include
compiled kernels, images, object files, or generated Doxygen HTML in ordinary
source commits. Generated HTML can be published separately with GitHub Pages.

## Recommended workflow: preserve upstream history

1. On GitHub, fork https://github.com/mit-pdos/xv6-public into your own account.
2. In Ubuntu, create a fresh working folder (preserve your existing xv6-public):

```bash
cd ~
git clone --branch xv6-rev7 https://github.com/mit-pdos/xv6-public.git xv6-lottery-work
cd xv6-lottery-work
git switch -c lottery-scheduler
```

3. Apply the accompanying `lottery-rev7.patch`, using its actual extracted path:

```bash
git apply --check /path/to/lottery-rev7.patch
git apply /path/to/lottery-rev7.patch
make check-host
python3 tests/run_qemu.py --policy LOTTERY
```

The patch targets the exact unmodified rev7 tag. If applying to a modified
checkout fails, use the fresh checkout above; do not reset away your own work.
The full-source folder in the archive can also be built directly without Git.

4. Inspect the changes, then connect your fork (replace YOUR-USERNAME):

```bash
git diff --stat
git remote rename origin upstream
git remote add origin https://github.com/YOUR-USERNAME/xv6-public.git
git add .
git commit -m "Implement lottery scheduling and comparison experiments on rev7"
git push -u origin lottery-scheduler
```

Configure Git with your own name/email if needed. Authenticate using GitHub's
supported credentials; do not put tokens into source files. Set your fork's
default branch to lottery-scheduler if you want visitors to see this project
first. Rename the fork on GitHub if desired and update origin accordingly.

## Explain your contribution

Describe the kernel changes you understand, experimental observations, and
limitations. Credit MIT and the references in SOURCES.md, and retain the AI
assistance statement or adapt it accurately to your own contribution. Never
claim that private course tests passed when only our independent tests ran.
If this is an actual course submission, follow its repository/submission rules;
the public portfolio workflow above is for your own project.

## Files to highlight

- README.md: overview and reproducible commands
- docs/IMPLEMENTATION.md: requirements, architecture, and measurement method
- docs/VALIDATION.md: actual validation and limitations
- proc.c, lottery.c, sysproc.c: kernel implementation
- lotterytest.c, schedcheck.c, tests/: experiments and checks
- Doxyfile.xv6: regenerate code-reference HTML

No GitHub repository has been created or pushed by the assistant. You control
the destination account and publish after reviewing the delivered source.
