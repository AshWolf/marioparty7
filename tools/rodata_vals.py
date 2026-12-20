#!/usr/bin/env python3
"""Print a unit's target .rodata objects as floats (vectors, padded floats, doubles).

Usage: python3 tools/rodata_vals.py <Rel> <file> [hexaddr ...]
Reads build/GP7E01/<Rel>/asm/REL/<Rel>/<file>.s; with addresses, prints only those labels.
"""
import re, struct, sys

rel, unit, want = sys.argv[1], sys.argv[2], [a.upper() for a in sys.argv[3:]]
path = f'build/GP7E01/{rel}/asm/REL/{rel}/{unit}.s'
name, vals = None, []
for line in open(path):
    if line.startswith('.obj lbl_1_rodata'):
        name, vals = line.split()[1].rstrip(','), []
        continue
    if name is None:
        continue
    m = re.match(r'\t\.(4byte|float|double) (\S+)', line)
    if m:
        k, v = m.groups()
        if k == '4byte' and not v.startswith('0x'):
            vals.append(v)
        elif k == '4byte':
            vals.append(round(struct.unpack('>f', bytes.fromhex(v[2:].zfill(8)))[0], 4))
        else:
            vals.append(float(v))
    elif line.startswith('.endobj'):
        if not want or name.split('_')[-1].upper() in want:
            print(name, vals)
        name = None
