#!/usr/bin/env python3
"""Split one existing file of a REL into several (like mksplit.py, but for any file).

Usage: python3 tools/resplit.py <Rel> <file> name=TEXTSTART ... [--write]
The first name keeps <file>'s text start. Rodata/data ranges come from tools/datamap.py
(first address each new file's functions use). Prints the new splits.txt block; with --write
it replaces <file>'s block in splits.txt, adds NonMatching configure.py lines after
<file>.c and writes stub sources for the new files. All .bss stays where it was.
Check the result with secdiff after writing each file.
"""
import re
import subprocess
import sys

rel, src = sys.argv[1], sys.argv[2]
write = '--write' in sys.argv
starts = [(a.split('=')[0], int(a.split('=')[1], 16)) for a in sys.argv[3:] if '=' in a]
root = '/home/claude/marioparty7'
sp_path = f'{root}/config/dll/rels/{rel}/splits.txt'
sp = open(sp_path).read()
m = re.search(r'REL/%s/%s\.c:\n((?:\t.*\n)+)' % (rel, src), sp)
block = m.group(0)
secs = {k: (int(a, 16), int(b, 16)) for k, a, b in re.findall(r'\t\.(\w+)\s+start:0x(\w+) end:0x(\w+)', m.group(1))}
tend = secs['text'][1]
starts.append(('END', tend))
out = subprocess.run(['python3', 'tools/datamap.py', rel, src], capture_output=True, text=True, cwd=root).stdout.splitlines()


def fileof(a):
    for i in range(len(starts) - 1):
        if starts[i][1] <= a < starts[i + 1][1]:
            return i


own = {}
for l in out:
    p = l.split()
    if not p or not p[0].startswith('fn_1_'):
        continue
    f = fileof(int(p[0][5:], 16))
    if f is None:
        continue
    for s in p[1:]:
        own.setdefault(s, set()).add(f)
res = {}
for kind, sec in (('r', 'rodata'), ('d', 'data')):
    if sec not in secs:
        continue
    items = sorted((int(k[1:], 16), v) for k, v in own.items() if k[0] == kind)
    firsts, bad, last = {}, [], -1
    for a, v in items:
        f = min(v)
        if len(v) > 1 or f < last:
            bad.append((hex(a), sorted(v)))
        last = max(last, f)
        firsts.setdefault(f, a)
    if bad:
        print(kind, 'shared or out of order:', bad[:12])
    res[sec] = firsts
txt = ''
n = len(starts) - 1
for i in range(n):
    name, ts = starts[i]
    te = starts[i + 1][1]
    txt += f'REL/{rel}/{name}.c:\n\t.text       start:0x{ts:08X} end:0x{te:08X}\n'
    for sec in ('rodata', 'data'):
        if sec not in res:
            continue
        f = res[sec]
        s = secs[sec][0] if i == 0 else f.get(i)
        if s is None:
            continue
        e = secs[sec][1]
        for j in range(i + 1, n):
            if j in f:
                e = f[j]
                break
        if s != e:
            txt += f'\t.{sec:<10} start:0x{s:08X} end:0x{e:08X}\n'
    if i == 0 and 'bss' in secs:
        txt += f'\t.bss        start:0x{secs["bss"][0]:08X} end:0x{secs["bss"][1]:08X}\n'
    txt += '\n'
print(txt)
if write:
    open(sp_path, 'w').write(sp.replace(block, txt[:-1] if block.endswith('\n') and not block.endswith('\n\n') else txt))
    c = open(f'{root}/configure.py').read()
    k0 = c.index(f'"{rel}"')
    j = c.index(f'REL/{rel}/{src}.c', k0)
    k = c.index('\n', j)
    line = c[c.rindex('\n', 0, j) + 1:k]
    line = line.replace('Matching', 'NonMatching') if 'NonMatching' not in line else line
    names = [s[0] for s in starts[1:-1]]
    c = c[:k] + ''.join('\n' + line.replace(f'{src}.c', f'{nm}.c') for nm in names) + c[k:]
    open(f'{root}/configure.py', 'w').write(c)
    for nm in names:
        open(f'{root}/src/REL/{rel}/{nm}.c', 'w').write('#include "game/object.h"\n')
    print('wrote', names)
