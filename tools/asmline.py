#!/usr/bin/env python3
"""One line per basic block of a REL file's target asm, for writing C from scratch.

Usage: python3 tools/asmline.py <Rel> <file> [fn ...] [--work lbl_1_bss_XX]
Runs casmc.py, folds int/uint-to-float conversions into I2F()/U2F(), puts rodata floats
inline as #value, and with --work prints `lwz rN, <sym>` as `rN=W` (the minigame's work
pointer). Save the output to a file once and read it by function with sed -n.
"""
import re, subprocess, sys
args = sys.argv[1:]
work = None
if '--work' in args:
    i = args.index('--work'); work = args[i + 1]; del args[i:i + 2]
rel, f = args[0], args[1]
fns = args[2:] or re.findall(r'^\.fn (\S+),', open(f'build/GP7E01/{rel}/asm/REL/{rel}/{f}.s').read(), re.M)
out = subprocess.run([sys.executable, 'tools/casmc.py', rel, f] + fns, capture_output=True, text=True).stdout
out = re.sub(r' \(=450360\d+\)', '', out)
out = re.sub(r'lfd f\d+, lbl_1_rodata_\w+\nxoris r\d+, (r\d+), 0x8000\nstw r\d+, 0x\w+\(r1\)\nlis r\d+, 0x4330\nstw r\d+, 0x\w+\(r1\)\nlfd f0, 0x\w+\(r1\)\nfsubs? (f\d+), f0, f\d+', r'\2=I2F(\1)', out)
out = re.sub(r'lfd f\d+, lbl_1_rodata_\w+\nstw (r\d+), 0x\w+\(r1\)\nlis r\d+, 0x4330\nstw r\d+, 0x\w+\(r1\)\nlfd f0, 0x\w+\(r1\)\nfsubs? (f\d+), f0, f\d+', r'\2=U2F(\1)', out)
out = re.sub(r'lbl_1_rodata_\w+ \(=([^)]*)\)', r'#\1', out)
if work:
    out = re.sub(r'lwz (r\d+), %s\b' % re.escape(work), r'\1=W', out)
res, cur = [], ''
for l in out.split('\n'):
    if l.startswith(('.L', '.fn', '.endfn', '.J')):
        if cur:
            res.append(cur)
        cur = l
    else:
        cur += ('; ' if cur else '') + l
res.append(cur)
print('\n'.join(res))
