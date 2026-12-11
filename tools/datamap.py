#!/usr/bin/env python3
"""List which .rodata/.data/.bss symbols each function of a target asm file uses.

Usage: python3 tools/datamap.py <Rel> [file]   (file defaults to main)

Used to find file boundaries inside a REL: a new literal pool (a repeated constant such
as 0.0f or the int-to-float magic double) starts a new .c file. See the playbook.
"""
import re
import sys

rel = sys.argv[1]
name = sys.argv[2] if len(sys.argv) > 2 else "main"
path = f"build/GP7E01/{rel}/asm/REL/{rel}/{name}.s"
fn = None
uses = {}
order = []
for line in open(path):
    m = re.match(r"\.fn (\S+?),", line)
    if m:
        fn = m.group(1)
        order.append(fn)
        uses[fn] = []
        continue
    if line.startswith(".endfn"):
        fn = None
        continue
    if fn is None:
        continue
    for sym in re.findall(r"\b(lbl_1_(?:rodata|data|bss)_[0-9A-F]+|jumptable_1_data_[0-9A-F]+)", line):
        short = sym.replace("lbl_1_rodata_", "r").replace("lbl_1_data_", "d").replace(
            "lbl_1_bss_", "b").replace("jumptable_1_data_", "j")
        if short not in uses[fn]:
            uses[fn].append(short)
for f in order:
    print(f.ljust(14), " ".join(uses[f]))
