#!/usr/bin/env python3
"""Print a .rodata/.data object as a C initializer of floats grouped in HuVecF triples.

Usage: python3 tools/cinit.py <Rel> <file> <symbol> [--int] [--group N]
Floats are printed with the shortest literal that round-trips (e.g. 1260.2f).
--fmt SPEC prints an array of structs: one char per 32-bit word (f float, i int, x hex,
p symbol/pointer as written), {} nests a sub-struct, e.g. --fmt "{fff}ii{fff}ffffff" for
M772_COLSEG.
--int prints 32-bit words as hex ints; .2byte prints as signed s16, .byte as hex; --group N sets the group size (default 3, 0 = flat).
"""
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def ff(v):
    if v == 0:
        return "-0.0f" if str(v).startswith("-") else "0.0f"
    for p in range(0, 10):
        s = "%.*f" % (p, v)
        if struct.unpack(">f", struct.pack(">f", float(s)))[0] == v:
            break
    else:
        s = repr(v)
    if "." not in s and "e" not in s:
        s += ".0"
    return s + "f"


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    rel, unit, sym = args[:3]
    as_int = "--int" in sys.argv
    fmt = None
    if "--fmt" in sys.argv:
        fmt = sys.argv[sys.argv.index("--fmt") + 1]
        args = [a for a in args if a != fmt]
    group = 3
    if "--group" in sys.argv:
        group = int(sys.argv[sys.argv.index("--group") + 1])
        args = [a for a in args if a != str(group)]
    sec = ".data" if "_data_" in sym else ".rodata"
    out = subprocess.run([sys.executable, str(ROOT / "tools/fasm.py"), rel, unit, sec],
                         capture_output=True, text=True).stdout
    m = re.search(rf"\.obj {re.escape(sym)},.*?\n(.*?)\.endobj", out, re.S)
    if not m:
        sys.exit(f"{sym} not found")
    vals = []
    for l in m.group(1).splitlines():
        l = l.strip()
        if l.startswith(".4byte 0x"):
            i = int(l.split()[1], 16)
            vals.append("0x%08X" % i if as_int else ff(struct.unpack(">f", struct.pack(">I", i))[0]))
        elif l.startswith(".2byte 0x"):
            i = int(l.split()[1], 16)
            vals.append(str(i - 0x10000 if i & 0x8000 else i))
        elif l.startswith(".byte 0x"):
            vals.append("0x%02X" % int(l.split()[1], 16))
        elif l.startswith(".float"):
            vals.append(ff(float(l.split()[1])))
        else:
            vals.append("/* %s */" % l)
    if fmt:
        words = []
        for l in m.group(1).splitlines():
            l = l.strip()
            if l.startswith(".4byte"):
                words.append(l.split()[1])
            elif l.startswith(".float"):
                words.append(hex(struct.unpack(">I", struct.pack(">f", float(l.split()[1])))[0]))
        n = sum(c in "fixp" for c in fmt)

        def conv(c, v):
            if c == "p" or not v.startswith("0x"):
                return v
            i = int(v, 16)
            if c == "f":
                return ff(struct.unpack(">f", struct.pack(">I", i))[0])
            if c == "i":
                return str(i - (1 << 32) if i & 0x80000000 else i)
            return "0x%X" % i

        def build(spec, w):
            out, k = [], 0
            while k < len(spec):
                c = spec[k]
                if c == "{":
                    depth, j = 1, k + 1
                    while depth:
                        depth += {"{": 1, "}": -1}.get(spec[j], 0)
                        j += 1
                    out.append("{ " + build(spec[k + 1:j - 1], w) + " }")
                    k = j
                    continue
                out.append(conv(c, next(w)))
                k += 1
            return ", ".join(out)

        for e in range(len(words) // n):
            print("    { %s }," % build(fmt, iter(words[e * n:(e + 1) * n])))
        return
    if group:
        rows = [vals[i:i + group] for i in range(0, len(vals), group)]
        print(",\n".join("    { %s }" % ", ".join(r) for r in rows))
    else:
        print(", ".join(vals))


main()
