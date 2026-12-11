#!/usr/bin/env python3
"""List minigame RELs (m7xx) by .text size, smallest first, and show which are started.

Usage: python3 tools/rel_queue.py [count]

Reads the section table of each orig/GP7E01/files/dll/m7*.rel. "started" means
configure.py already lists C files for it (Matching or NonMatching). Skip m718 (no REL).
"""
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
count = int(sys.argv[1]) if len(sys.argv) > 1 else 15
cfg = (ROOT / "configure.py").read_text()
rows = []
for rel in sorted((ROOT / "orig/GP7E01/files/dll").glob("m7*.rel")):
    data = rel.read_bytes()
    num, off = struct.unpack(">II", data[0x0C:0x14])
    text = 0
    for i in range(num):
        so, size = struct.unpack(">II", data[off + i * 8:off + i * 8 + 8])
        if so & 1:  # executable section
            text += size
    name = rel.stem
    started = re.search(rf'"REL/{re.escape(name)}/(?!runtime)\w+\.c"', cfg) is not None
    rows.append((text, name, started))
rows.sort()
shown = 0
for text, name, started in rows:
    if started:
        continue
    print(f"{name:12} .text 0x{text:X}")
    shown += 1
    if shown >= count:
        break
print("started:", " ".join(n for _, n, s in rows if s))
