#!/usr/bin/env python3
"""Behaviour check for a NON-matching function: compare what it does, not how.

Usage: python3 tools/logicchk.py <Rel> <unit> <function>   (run ninja first)

Prints differences between target asm and the compiled object in:
  calls    - the ordered sequence of `bl` targets (a diff, so a missing or extra call,
             or calls in a different order, shows up with its neighbours)
  consts   - float/double literal values loaded (by value, so pool names don't matter)
  ints     - immediates of li/cmpwi/cmplwi/mulli/addi/subi (counts)
  symbols  - data/bss symbols referenced (counts)
Register allocation, scheduling and stack layout are ignored. A clean result does not
prove equivalence, but a non-empty one points at a real logic slip worth reading.
Loop unrolling or a merged loop changes counts, and a string literal pooled under another
name shows as an odd const plus a missing lbl_1_data symbol; judge those lines by eye.
"""
import collections
import difflib
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
rel, unit, fn = sys.argv[1:4]
target = (ROOT / f"build/GP7E01/{rel}/asm/REL/{rel}/{unit}.s").read_text()
obj = ROOT / f"build/GP7E01/src/REL/{rel}/{unit}.o"
with tempfile.TemporaryDirectory() as td:
    out = Path(td) / "base.s"
    subprocess.run([str(ROOT / "build/tools/dtk") + (".exe" if __import__("os").name == "nt" else ""), "elf", "disasm", str(obj), str(out)],
                   check=True, capture_output=True)
    base = out.read_text()


def pool(text):
    vals = {}
    for m in re.finditer(r"^\.obj (\"?[^\s,]+\"?), \w+\n((?:\t.*\n)+)\.endobj", text, re.M):
        name = m.group(1).strip('"')
        if re.match(r"lbl_\d+_(data|bss)_", name):
            continue
        body = m.group(2).split("\n")[0].strip()
        kind, _, v = body.partition(" ")
        try:
            if kind == ".float":
                vals[name] = float(v)
            elif kind == ".double":
                vals[name] = float(v)
            elif kind == ".4byte" and len(m.group(2).strip().split("\n")) == 1:
                vals[name] = round(struct.unpack(">f", int(v, 16).to_bytes(4, "big"))[0], 6)
            elif kind == ".4byte":
                hi, lo = [int(x.strip().split()[1], 16) for x in m.group(2).strip().split("\n")[:2]]
                vals[name] = struct.unpack(">d", ((hi << 32) | lo).to_bytes(8, "big"))[0]
        except (ValueError, IndexError):
            pass
    return vals


def scan(text):
    m = re.search(rf"^\.fn {re.escape(fn)},.*?^\.endfn {re.escape(fn)}\n", text, re.S | re.M)
    if not m:
        sys.exit(f"{fn} not found")
    vals = pool(text)
    calls, consts, ints, syms = [], collections.Counter(), collections.Counter(), collections.Counter()
    for line in m.group(0).splitlines():
        mm = re.match(r"/\* [0-9A-F]+ [0-9A-F]+  (?:[0-9A-F]{2} ){4}\*/\t(\S+)\s*(.*)", line)
        if not mm:
            continue
        op, args = mm.groups()
        if op == "bl":
            calls.append(args.strip())
            continue
        for s in re.findall(r"(\"?[@\w$]+\"?)@l\b", args):
            s = s.strip('"')
            if s in vals:
                consts[vals[s]] += 1
            elif re.match(r"lbl_1_(data|bss)_|[A-Za-z_]", s) and not s.startswith("@"):
                syms[s] += 1
        if op in ("li", "cmpwi", "cmplwi", "mulli", "addi", "subi"):
            if "@" in args or "(r1)" in args or args.startswith("r1,") or ", r1," in args:
                continue
            imm = args.split(",")[-1].strip()
            if re.fullmatch(r"-?0x[0-9a-fA-F]+|-?\d+", imm):
                ints[f"{op} {int(imm, 0)}"] += 1
    return calls, consts, ints, syms


t, c = scan(target), scan(base)
clean = True
d = [l for l in difflib.unified_diff(t[0], c[0], "target calls", "compiled calls", n=2, lineterm="")]
if d:
    clean = False
    print("\n".join(d[:80]))
for label, a, b in (("consts", t[1], c[1]), ("ints", t[2], c[2]), ("symbols", t[3], c[3])):
    keys = sorted(set(a) | set(b), key=str)
    diff = [f"  {k}: target {a[k]} compiled {b[k]}" for k in keys if a[k] != b[k]]
    if label == "consts":
        miss = [k for k in a if k not in b] + [k for k in b if k not in a]
        diff = [x for x in diff if any(str(k) in x for k in miss)] or []
    if diff:
        clean = False
        print(f"{label}:")
        print("\n".join(diff[:40]))
print(f"{len(t[0])} calls target, {len(c[0])} compiled; " + ("no differences found" if clean else "read the lines above"))
