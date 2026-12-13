#!/usr/bin/env python3
"""Propose renames for called functions/labels by zipping call sequences of twin functions.
usage: callmap.py <RefRel> <Rel> <map.json>   (map.json 'funcs' holds known twin pairs)
Prints 'old new count' for each ref callee whose twin callee is consistent."""
import sys, json, difflib, re, glob, collections
ref, rel, mp = sys.argv[1:4]
pairs = json.load(open(mp))['funcs']
def load(r):
    out = {}; cur = None
    for p in glob.glob(f'build/GP7E01/{r}/asm/REL/{r}/*.s'):
        for line in open(p):
            m = re.match(r'\.fn (\S+),', line)
            if m: cur = m.group(1); out[cur] = []; continue
            if line.startswith('.endfn'): cur = None; continue
            if cur:
                m = re.search(r'\bbl (fn_1_\w+)', line)
                if m: out[cur].append(m.group(1))
    return out
A, B = load(ref), load(rel)
votes = collections.defaultdict(collections.Counter)
for a, b in pairs.items():
    if a in A and b in B:
        sa = [pairs.get(x, x) for x in A[a]]
        sm = difflib.SequenceMatcher(None, sa, B[b], autojunk=False)
        for op, i1, i2, j1, j2 in sm.get_opcodes():
            if op in ('equal', 'replace') and i2 - i1 == j2 - j1:
                for x, y in zip(A[a][i1:i2], B[b][j1:j2]): votes[x][y] += 1
for x, c in sorted(votes.items()):
    if x in pairs: continue
    (y, n), = c.most_common(1)
    print(x, y, n, '' if len(c) == 1 else f'conflict {dict(c)}')
