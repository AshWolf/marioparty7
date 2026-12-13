#!/usr/bin/env python3
"""Dump a REL file's target .rodata objects with float/double values; flag repeats.

Usage: python3 tools/rodump.py <Rel> [file]   (file defaults to main)

A constant that repeats (marked "DUP of XX") usually starts a new C file's literal pool:
see the playbook on multi-file RELs. Also prints which functions use each object.
"""
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
rel = sys.argv[1]
unit = sys.argv[2] if len(sys.argv) > 2 else "main"
asm = (ROOT / f"build/GP7E01/{rel}/asm/REL/{rel}/{unit}.s").read_text()

users = {}
fn = None
for line in asm.splitlines():
    m = re.match(r"\.fn (\w+),", line)
    if m:
        fn = m.group(1)
    elif line.startswith(".endfn"):
        fn = None
    elif fn:
        for sym in re.findall(r"lbl_1_rodata_[0-9A-F]+", line):
            users.setdefault(sym, [])
            if fn not in users[sym]:
                users[sym].append(fn)

seen = {}
for m in re.finditer(r"# \.rodata:0x[0-9A-F]+ [^\n]*\n\.obj (\S+), \w+\n(.*?)\.endobj", asm, re.S):
    name, body = m.group(1), m.group(2)
    data = b""
    for w in re.findall(r"\.(4byte|byte|2byte|double|float|string|asciz) ([^\n]+)", body):
        kind, vals = w
        for v in vals.split(","):
            v = v.strip()
            if kind == "4byte":
                try:
                    data += struct.pack(">I", int(v, 16) & 0xFFFFFFFF)
                except ValueError:  # a pointer (relocation) inside .rodata
                    data += b"\0\0\0\0"
            elif kind == "2byte":
                data += struct.pack(">H", int(v, 16) & 0xFFFF)
            elif kind == "float":
                data += struct.pack(">f", float(v))
            elif kind == "double":
                data += struct.pack(">d", float(v))
            elif kind in ("string", "asciz"):
                data += v.strip('"').encode() + (b"\0" if kind == "asciz" else b"")
                break
            elif kind == "byte":
                data += bytes([int(v, 16) & 0xFF])
    if len(data) == 4:
        val = f"{struct.unpack('>f', data)[0]:g}f"
    elif len(data) == 8:
        val = f"{struct.unpack('>d', data)[0]:g}"
    else:
        val = data[:16].hex() + ("..." if len(data) > 16 else "")
    dup = f"  DUP of {seen[data]}" if data in seen and len(data) in (4, 8) else ""
    seen.setdefault(data, name)
    print(f"{name:24} {len(data):4X} {val:22} {','.join(users.get(name, []))}{dup}")
