#!/usr/bin/env python3
"""Copy a matched library .c file into another REL, renaming functions and data.

Usage: python3 tools/libport.py <src.c> <map.json> <out.c> [--extern-bss]

<map.json> comes from `tools/libmatch.py ... --map`. Every fn_1_X / lbl_1_{bss,data}_X
in <src.c> found in the map is renamed (fn_1_X_i inline twins too). Names not in the map
are listed so you can delete or rewrite those functions. --extern-bss turns top-level
bss definitions (`T lbl_1_bss_X...;` with no initializer) into `extern` declarations, for
RELs whose .bss lives in main.c.
"""
import json
import re
import sys

src, mp, out = sys.argv[1:4]
m = json.load(open(mp))
ren = dict(m["funcs"])
ren.update(m["data"])
t = open(src).read()
missing = set()


def sub(mm):
    n = mm.group(1)
    if n in ren:
        return ren[n]
    missing.add(n)
    return n


t = re.sub(r"\b(fn_1_[0-9A-F]+|lbl_1_(?:bss|data)_[0-9A-F]+)(?=\b|_i\b)", sub, t)
if "--extern-bss" in sys.argv:
    t = re.sub(r"^((?!extern|static)[A-Za-z_][\w \*]*\blbl_1_bss_[0-9A-F]+(?:\[\w+\])*;)$",
               r"extern \1", t, flags=re.M)
open(out, "w").write(t)
if missing:
    print("not in map:", " ".join(sorted(missing)))
