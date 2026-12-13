#!/usr/bin/env python3
"""Compact target asm for reading: `python3 tools/casm.py <Rel> <file> <function>`.

Folds `lis rA, sym@ha` + `addi rB, rA, sym@l` into `la rB, sym`, and a following
`lwz/lfs/lfd/lha/lbz rC, 0x0(rB)` into `lwz rC, sym` (likewise stores), and puts
float constants from .rodata next to their names. Only for reading; diff with fdiff.py.
Jump-table targets get labels `.J_<addr>:`, so switch cases can be found.
"""
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def fasm(args):
    return subprocess.run([sys.executable, str(ROOT / "tools/fasm.py")] + args,
                          capture_output=True, text=True).stdout.splitlines()


def rodata_values(rel, f):
    vals = {}
    name = None
    for l in fasm([rel, f, ".rodata"]):
        l = l.strip()
        m = re.match(r"\.obj (\S+),", l)
        if m:
            name = m.group(1)
            vals[name] = []
            continue
        if name is None:
            continue
        if l.startswith(".float") or l.startswith(".double"):
            vals[name].append(l.split()[1])
        elif l.startswith(".4byte 0x"):
            i = int(l.split()[1], 16)
            vals[name].append("%g" % struct.unpack(">f", struct.pack(">I", i))[0])
    return {k: v[0] for k, v in vals.items() if len(v) == 1}


def main():
    rel, f, fn = sys.argv[1:4]
    consts = rodata_values(rel, f)
    raw = [l.strip() for l in fasm([rel, f, fn, "--addr"])]
    targets = set()
    for p in (ROOT / f"build/GP7E01/{rel}/asm/REL/{rel}").glob("*.s"):
        for m in re.finditer(r"\.4byte " + re.escape(fn) + r"\+0x([0-9A-F]+)", p.read_text(), re.I):
            targets.add(int(m.group(1), 16))
    lines = []
    base = None
    for l in raw:
        m = re.match(r"([0-9A-F]{5}) (.*)", l)
        if m:
            a = int(m.group(1), 16)
            if base is None:
                base = a
            if a - base in targets:
                lines.append(".J_%05X:" % a)
            l = m.group(2)
        lines.append(l)
    out = []
    i = 0
    while i < len(lines):
        l = lines[i]
        m = re.match(r"lis (r\d+), (\S+)@ha$", l)
        if m and i + 1 < len(lines):
            m2 = re.match(r"addi (r\d+), (r\d+), (\S+)@l$", lines[i + 1])
            if m2 and m2.group(2) == m.group(1) and m2.group(3) == m.group(2):
                sym, reg = m.group(2), m2.group(1)
                nxt = lines[i + 2] if i + 2 < len(lines) else ""
                m3 = re.match(r"(l\w+|st\w+) (\S+), 0x0\(" + reg + r"\)$", nxt)
                c = " (=%s)" % consts[sym] if sym in consts else ""
                if m3:
                    out.append("%s %s, %s%s" % (m3.group(1), m3.group(2), sym, c))
                    i += 3
                else:
                    out.append("la %s, %s%s" % (reg, sym, c))
                    i += 2
                continue
        out.append(l)
        i += 1
    print("\n".join(out))


main()
