#!/usr/bin/env python3
"""Try declaration orders for one function's local variables and report fchk for each.

Usage: python3 tools/declperm.py <rel> <file> <fn> '<json list of orders>'
Each order is a list of full declarations without ';', e.g. ["float t", "float dist"].
The block replaced is the run of local declarations (lines ending in ';' with no '=' and
no '(') that holds the first one named. The source file is restored afterwards.
Float/int register colouring follows declaration order, so a register swap between two
locals is often fixed by moving one declaration up or down.
"""
import json, re, subprocess, sys

rel, file, fn, orders = sys.argv[1], sys.argv[2], sys.argv[3], json.loads(sys.argv[4])
path = 'src/REL/%s/%s.c' % (rel, file)
base = open(path).read()
m = re.search(r'^[^\n;]*\b%s\([^;{]*\)\s*\n\{' % re.escape(fn), base, re.M)
if not m:
    sys.exit('definition of %s not found' % fn)
start = m.end()
body_end = base.index('\n}\n', start)
lines = base[start:body_end].split('\n')
names = {o.split()[-1].lstrip('*') for order in orders for o in order}
isdecl = lambda l: l.strip().endswith(';') and '=' not in l and '(' not in l and l.startswith('    ') and not l.startswith('        ')
idx = [i for i, l in enumerate(lines) if isdecl(l) and l.strip().rstrip(';').split()[-1].lstrip('*') in names]
if not idx:
    sys.exit('no declarations of %s found' % sorted(names))
i0, i1 = idx[0], idx[-1] + 1
try:
    for order in orders:
        new = lines[:i0] + ['    %s;' % d for d in order] + lines[i1:]
        open(path, 'w').write(base[:start] + '\n'.join(new) + base[body_end:])
        out = subprocess.run(['python3', 'tools/fchk.py', rel, file, fn], capture_output=True, text=True).stdout.strip().splitlines()
        print(out[0] if out else 'no output', '<-', ', '.join(order))
finally:
    open(path, 'w').write(base)
