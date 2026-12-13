#!/usr/bin/env python3
"""Suggest file boundaries in a one-file REL from repeated .rodata constants.

Usage: python3 tools/splitscan.py <Rel> [file]   (file defaults to main)

A constant whose value already appeared earlier in the current pool (0.0f, 1.0f, the int-to-float
magic double...) starts a new literal pool, so a new .c file. For each such repeat this
prints the rodata address, the value, and the first function (in .text order) that uses
any rodata at or after that address; that function is the first one of the new file.
Check the result against tools/datamap.py before editing splits.txt.
"""
import re
import sys

rel = sys.argv[1]
name = sys.argv[2] if len(sys.argv) > 2 else "main"
path = f"build/GP7E01/{rel}/asm/REL/{rel}/{name}.s"
text = open(path).read()

# rodata objects: address -> list of values
objs = []
sec = None
cur = None
for line in text.splitlines():
    m = re.match(r"(?:\.section )?(\.text|\.rodata|\.data|\.bss|\.ctors|\.dtors)\b", line)
    if m:
        sec = m.group(1)
        continue
    if sec != ".rodata":
        continue
    m = re.match(r"\.obj (lbl_1_rodata_([0-9A-F]+)),", line)
    if m:
        cur = [int(m.group(2), 16), []]
        objs.append(cur)
        continue
    m = re.search(r"\t\.(float|double) (\S+)", line)
    if m and cur is not None:
        cur[1].append(m.group(1)[0] + m.group(2))
    m = re.search(r"\t\.4byte (0x[0-9A-Fa-f]+)$", line)
    if m and cur is not None:
        cur[1].append(m.group(1))

# function -> min rodata address used
fnuse = []
fn = None
for line in text.splitlines():
    m = re.match(r"\.fn (\S+?),", line)
    if m:
        fn = [m.group(1), []]
        fnuse.append(fn)
        continue
    if fn is None:
        continue
    for a in re.findall(r"lbl_1_rodata_([0-9A-F]+)", line):
        fn[1].append(int(a, 16))

seen = set()
for addr, vals in objs:
    if not 1 <= len(vals) <= 2:
        continue
    v = vals[0] if len(vals) == 1 else tuple(vals)
    if v in seen:
        first = next((f for f, us in fnuse if any(u >= addr for u in us)), None)
        print(f"rodata 0x{addr:X} {str(v):<24} first user {first}")
        seen = set()
    seen.add(v)
