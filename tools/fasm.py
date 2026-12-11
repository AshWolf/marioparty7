#!/usr/bin/env python3
"""Print target asm compactly: one function, or a data section, of a REL file.

Usage: python3 tools/fasm.py <Rel> <file> <function|.rodata|.data|.bss> [--addr]
       (<file> is the split name without .c, e.g. main)
--addr keeps the in-section offsets on each line.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
rel, unit, what = sys.argv[1:4]
keep_addr = "--addr" in sys.argv
text = (ROOT / f"build/GP7E01/{rel}/asm/REL/{rel}/{unit}.s").read_text()
if what.startswith("."):
    m = re.search(rf"^\{what}\n(.*?)(?=^\.(?:text|rodata|data|bss)\n|\Z)", text, re.S | re.M)
    body = m.group(1) if m else ""
else:
    m = re.search(rf"^\.fn {re.escape(what)},.*?^\.endfn {re.escape(what)}\n", text, re.S | re.M)
    body = m.group(0) if m else f"{what} not found"
for line in body.splitlines():
    if not line.strip() or line.startswith(".balign") or line.startswith("# "):
        continue
    mm = re.match(r"/\* ([0-9A-F]+) [0-9A-F]+  (?:[0-9A-F]{2} ){4}\*/\t(.*)", line)
    if mm:
        print((mm.group(1)[-5:] + " " if keep_addr else "") + mm.group(2))
    else:
        print(line)
