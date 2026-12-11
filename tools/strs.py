#!/usr/bin/env python3
"""Print the .data objects of a REL file's target asm that look like C strings.

Usage: python3 tools/strs.py <Rel> [file ...]   (default: every file of the REL)
"""
import re
import sys
from pathlib import Path

rel = sys.argv[1]
base = Path(f"build/GP7E01/{rel}/asm/REL/{rel}")
files = sys.argv[2:] or sorted(p.stem for p in base.glob("*.s"))
for f in files:
    s = (base / f"{f}.s").read_text()
    for m in re.finditer(r"\.obj (\w+), \w+\n(.*?)\.endobj", s, re.S):
        body = m.group(2)
        bs = b"".join(bytes.fromhex(x) for x in re.findall(r"\.4byte 0x([0-9A-F]{8})", body))
        bs += b"".join(x.encode() for x in re.findall(r'\.string "(.*?)"', body))
        t = bs.split(b"\0")[0]
        if len(t) > 2 and all(32 <= c < 127 or c == 10 for c in t):
            print(f, m.group(1), repr(t.decode()))
