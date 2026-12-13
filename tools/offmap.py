#!/usr/bin/env python3
"""Collect struct-offset remaps from fdiff output: where target and compiled lines differ only
in a displacement (e.g. lwz r0, 0x1f4(r31) vs lwz r0, 0x1e4(r31)), print compiled->target counts.
Use after porting a sibling REL whose structs moved, to find the new field offsets.
usage: offmap.py <Rel> <file> fn...   (run fchk first so the object is fresh)"""
import sys, re, subprocess, collections
rel, unit, *fns = sys.argv[1:]
votes = collections.Counter()
for fn in fns:
    out = subprocess.run([sys.executable, 'tools/fdiff.py', rel, unit, fn, '-a'], capture_output=True, text=True).stdout
    lines = out.splitlines()
    minus = [l[1:] for l in lines if l.startswith('-') and not l.startswith('---')]
    plus = [l[1:] for l in lines if l.startswith('+') and not l.startswith('+++')]
    for t, c in zip(minus, plus):
        mt = re.sub(r'(-?0x[0-9a-f]+)\((r\d+)\)', r'#(\2)', t); mc = re.sub(r'(-?0x[0-9a-f]+)\((r\d+)\)', r'#(\2)', c)
        if mt == mc:
            a = re.findall(r'(-?0x[0-9a-f]+)\(r\d+\)', t); b = re.findall(r'(-?0x[0-9a-f]+)\(r\d+\)', c)
            for x, y in zip(b, a):
                if x != y: votes[(int(x, 16), int(y, 16))] += 1
for (c, t), n in sorted(votes.items()):
    print(f'{c:#x} -> {t:#x}  x{n}  (+{t-c:#x})')
