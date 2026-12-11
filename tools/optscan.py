#!/usr/bin/env python3
"""Guess per function whether it was compiled at -O0 or optimized.
Usage: tools/optscan.py <Rel> [file...]
-O0 code spills parameters to the stack right after the prologue (stw r3,..(r1)) and
reloads every value; optimized code moves parameters to r31.. (mr r31,r3) and keeps them.
Prints per function: O0/OPT/? and the evidence counts."""
import re, sys, glob, os
rel = sys.argv[1]
d = f"build/GP7E01/{rel}/asm/REL/{rel}"
files = sys.argv[2:] or sorted(os.path.basename(p)[:-2] for p in glob.glob(d + "/*.s"))
for f in files:
    cur = None; ins = []
    def flush():
        if not cur: return
        head = ins[:12]
        spill = sum(1 for i in head if re.match(r"(stw|sth|stb|stfs|stfd) (r[3-9]|r10|f[1-8]), -?0x\w+\(r1\)", i))
        mov = sum(1 for i in head if re.match(r"(mr r(2\d|3[01]), r([3-9]|10)|fmr f(2\d|3[01]), f[1-8])$", i))
        reload = sum(1 for i in ins if re.match(r"(lwz|lha|lhz|lbz|lfs) \w+, -?0x\w+\(r1\)", i))
        kind = "O0" if spill and not mov else "OPT" if mov and not spill else "?"
        print(f"{f:10} {cur:14} {len(ins):5} {kind:4} spill={spill} mov={mov} stackloads={reload}")
    for line in open(f"{d}/{f}.s"):
        m = re.match(r"\.fn (\S+),", line)
        if m: flush(); cur = m.group(1); ins = []; continue
        if line.startswith(".endfn"): flush(); cur = None; continue
        m = re.search(r"\*/\t(.*)", line)
        if cur and m: ins.append(m.group(1).strip())
