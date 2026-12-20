#!/usr/bin/env python3
"""Print a .rodata/.data object as a C initializer of floats grouped in HuVecF triples.

Usage: python3 tools/cinit.py <Rel> <file> <symbol> [--int] [--group N]
Floats are printed with the shortest literal that round-trips (e.g. 1260.2f).
--fmt SPEC prints an array of structs: one char per field (f float, i int, x hex, p symbol/pointer
as written: 4 bytes; h s16, H u16: 2 bytes; b u8 hex, c s8: 1 byte), {} nests a sub-struct.
Trailing bytes that do not fill an entry are printed as a comment, e.g. --fmt "{fff}ii{fff}ffffff" for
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
        # Byte stream of the object; pointer words are kept by offset.
        data, syms = bytearray(), {}
        for l in m.group(1).splitlines():
            l = l.split("#")[0].strip()
            k, _, v = l.partition(" ")
            if k == ".4byte":
                if v.startswith("0x"):
                    data += int(v, 16).to_bytes(4, "big")
                else:
                    syms[len(data)] = v
                    data += bytes(4)
            elif k == ".float":
                data += struct.pack(">f", float(v))
            elif k == ".2byte":
                for x in v.split(","):
                    data += int(x.strip(), 16).to_bytes(2, "big")
            elif k == ".byte":
                for x in v.split(","):
                    data += int(x.strip(), 16).to_bytes(1, "big")
        size = {"f": 4, "i": 4, "x": 4, "p": 4, "h": 2, "H": 2, "b": 1, "c": 1}
        n = sum(size.get(c, 0) for c in fmt)

        def conv(c, off):
            if c == "p" or off in syms:
                return syms.get(off, "0x%X" % int.from_bytes(data[off:off + 4], "big"))
            raw = data[off:off + size[c]]
            i = int.from_bytes(raw, "big")
            if c == "f":
                return ff(struct.unpack(">f", raw)[0])
            if c == "i":
                return str(i - (1 << 32) if i & 0x80000000 else i)
            if c == "h":
                return str(i - 0x10000 if i & 0x8000 else i)
            if c == "H":
                return str(i)
            if c == "c":
                return str(i - 0x100 if i & 0x80 else i)
            if c == "b":
                return "0x%02X" % i
            return "0x%X" % i

        def build(spec, pos):
            out, k = [], 0
            while k < len(spec):
                c = spec[k]
                if c == "{":
                    depth, j = 1, k + 1
                    while depth:
                        depth += {"{": 1, "}": -1}.get(spec[j], 0)
                        j += 1
                    inner, pos = build(spec[k + 1:j - 1], pos)
                    out.append("{ " + inner + " }")
                    k = j
                    continue
                out.append(conv(c, pos))
                pos += size[c]
                k += 1
            return ", ".join(out), pos

        cnt = len(data) // n
        for e in range(cnt):
            print("    { %s }," % build(fmt, e * n)[0])
        if len(data) % n:
            print("    /* %d trailing bytes: %s */" % (len(data) % n, data[cnt * n:].hex()))
        return
    if group:
        rows = [vals[i:i + group] for i in range(0, len(vals), group)]
        print(",\n".join("    { %s }" % ", ".join(r) for r in rows))
    else:
        print(", ".join(vals))


main()
