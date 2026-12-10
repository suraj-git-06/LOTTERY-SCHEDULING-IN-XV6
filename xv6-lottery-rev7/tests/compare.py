#!/usr/bin/env python3
"""Run comparable one-CPU experiments; results go to results/*.csv."""
import pathlib,subprocess,sys
root=pathlib.Path(__file__).resolve().parents[1]
for mode,seed in [('RR',1),('PRIORITY',1),('LOTTERY',1),('LOTTERY',2),('LOTTERY',3)]:
    subprocess.run([sys.executable,str(root/'tests/run_qemu.py'),'--policy',mode,'--seed',str(seed)],check=True)
print('All experiments completed. CSV shares use basis points: 100 bp = 1%.')
