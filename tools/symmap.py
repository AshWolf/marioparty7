#!/usr/bin/env python3
"""Pair symbol names after a sibling port: where target and compiled asm lines differ only in a
symbol (e.g. lbl_1_bss_B0 vs Obss_68), print 'compiled target count'. Rename the compiled-side
names to the target ones and rebuild.
usage: symmap.py <Rel> <file> fn...   (run fchk first so the object is fresh)"""
import sys, re, subprocess, collections
rel, unit, *fns = sys.argv[1:]
votes = collections.Counter()
sym = re.compile(r'[A-Za-z_][A-Za-z0-9_]*')
for fn in fns:
    out = subprocess.run([sys.executable, 'tools/fdiff.py', rel, unit, fn, '-a'], capture_output=True, text=True).stdout
    lines = out.splitlines()
    minus = [l[1:] for l in lines if l.startswith('-') and not l.startswith('---')]
    plus = [l[1:] for l in lines if l.startswith('+') and not l.startswith('+++')]
    for t, c in zip(minus, plus):
        ts, cs = sym.split(t), sym.split(c)
        if ts != cs:
            continue
        tn, cn = sym.findall(t), sym.findall(c)
        if len(tn) != len(cn):
            continue
        for a, b in zip(cn, tn):
            if a != b:
                votes[(a, b)] += 1
for (a, b), n in sorted(votes.items()):
    print(a, b, n)
