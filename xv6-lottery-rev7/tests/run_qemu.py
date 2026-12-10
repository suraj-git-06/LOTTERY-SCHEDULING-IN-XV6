#!/usr/bin/env python3
"""Build, boot, validate APIs, and measure three CPU-bound workers.
Uses only Python's standard library. This is NOT the course's MP2 suite.
"""
import argparse, csv, os, pathlib, re, selectors, shlex, subprocess, time
ROOT = pathlib.Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser()
p.add_argument('--policy', choices=['LOTTERY','RR','PRIORITY'], default='LOTTERY')
p.add_argument('--seed', type=int, default=1)
p.add_argument('--ticks', type=int, default=1000)
p.add_argument('--cpus', type=int, default=1)
a = p.parse_args()
if a.ticks < 200 or a.ticks > 100000: p.error('--ticks must be 200..100000')
if not 0 <= a.seed < 2**64: p.error('--seed must fit an unsigned 64-bit integer')
if not 1 <= a.cpus <= 8: p.error('--cpus must be 1..8')
results = ROOT / 'results'; results.mkdir(exist_ok=True)
stem = f'{a.policy.lower()}-seed{a.seed}-cpu{a.cpus}'
with (results / (stem+'-build.log')).open('w') as log:
    subprocess.run(['make','-j2',f'SCHED={a.policy}',f'SEED={a.seed}','xv6.img'],cwd=ROOT,stdout=log,stderr=subprocess.STDOUT,check=True)
cmd = shlex.split(os.environ.get('QEMU','qemu-system-i386')) + [
    '-display','none','-monitor','none','-serial','stdio','-no-reboot','-nic','none',
    '-smp',str(a.cpus),'-m','512',
    '-drive','file=xv6.img,index=0,media=disk,format=raw',
    '-drive','file=fs.img,index=1,media=disk,format=raw']
q = subprocess.Popen(cmd,cwd=ROOT,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
sel = selectors.DefaultSelector(); sel.register(q.stdout,selectors.EVENT_READ)
log = (results / (stem+'.log')).open('wb')
rows = []
def until_prompt(timeout=60):
    data = b''; deadline = time.monotonic()+timeout
    while time.monotonic()<deadline:
        for key,_ in sel.select(min(1,max(0,deadline-time.monotonic()))):
            chunk = os.read(key.fd,8192)
            if not chunk: raise RuntimeError('QEMU exited: '+data.decode(errors='replace'))
            log.write(chunk); log.flush(); data += chunk
            if b'panic:' in data: raise RuntimeError(data.decode(errors='replace'))
            if data.endswith(b'$ '): return data.decode(errors='replace')
    raise TimeoutError(data.decode(errors='replace'))
def command(s,timeout=60):
    q.stdin.write((s+'\n').encode()); q.stdin.flush()
    return until_prompt(timeout)
try:
    boot=until_prompt()
    assert f'scheduler: {a.policy}' in boot, boot
    out=command('schedcheck')
    assert 'SCHEDCHECK PASS failures=0' in out and '\nFAIL ' not in out, out
    print(f'{stem}: syscall/inheritance/overflow checks PASS',flush=True)
    out=command('ps'); assert 'DISPATCHES' in out,out
    for scenario,weights in [('equal',(1,1,1)),('weighted',(10,20,30))]:
        out=command('lotterytest '+str(a.ticks)+' '+' '.join(map(str,weights)), max(60,a.ticks/10))
        found=re.findall(r'RESULT policy=(\w+) pid=(\d+) tickets=(\d+) dispatches=(\d+) actual_bp=(\d+) expected_bp=(\d+)',out)
        assert len(found)==3,out
        for policy,pid,tickets,dispatches,actual,expected in found:
            row=dict(scenario=scenario,policy=policy,seed=a.seed,cpus=a.cpus,pid=int(pid),tickets=int(tickets),dispatches=int(dispatches),actual_bp=int(actual),expected_bp=int(expected))
            rows.append(row)
            # Single-core statistical check: broad tolerance avoids treating
            # normal short-run randomness as a deterministic failure.
            if a.cpus==1:
                tolerance=1000 if a.ticks<1000 else 700
                assert abs(row['actual_bp']-row['expected_bp'])<=tolerance,out
        assert sum(int(x[3]) for x in found)>0,out
        print(f'{stem} {scenario}: '+', '.join(f'{x[4]} bp' for x in found),flush=True)
    # Multicore runs verify liveness/APIs, not single-CPU proportionality.
    with (results/(stem+'.csv')).open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
    print('QEMU CHECK PASS',flush=True)
finally:
    q.terminate()
    try: q.wait(timeout=5)
    except subprocess.TimeoutExpired: q.kill();q.wait()
    log.close();sel.close()
