#!/usr/bin/env python3
"""Find a known library's functions inside another REL by instruction shape.

Usage: python3 tools/libmatch.py <RefRel> <ref-file> <Rel> [file] [--map out.json]

Each function becomes its mnemonic sequence (operands ignored). The two lists are
aligned with difflib; equal runs are printed as ref..ref <-> fn..fn, and changed runs
list both sides with instruction counts. --map writes {ref_fn: fn} for functions whose
shape is identical, plus a "data" map {ref_sym: sym} from the data symbols the paired
functions use (in order of use), for renaming a ported .c file.
Example: the camera/light/sound library of m738/m773 (src/REL/m773Dll/b.c).
"""
import difflib
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def funcs(rel, f):
    out = subprocess.run([sys.executable, str(ROOT / "tools/fasm.py"), rel, f, ".text"],
                         capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
    res, cur, body = [], None, []
    for l in out:
        m = re.match(r"\.fn (\S+),", l)
        if m:
            cur, body = m.group(1), []
            continue
        if l.startswith(".endfn"):
            res.append((cur, body))
            cur = None
            continue
        s = l.strip()
        if cur and s and not s.startswith(".") and not s.endswith(":") and not s.startswith("/*"):
            body.append(s)
    return res


def syms(body):
    out = []
    for ins in body:
        for m in re.finditer(r"\b(lbl_1_(?:bss|data|rodata)_[0-9A-F]+)", ins):
            out.append(m.group(1))
    return out


def main():
    args = sys.argv[1:]
    mapout = None
    if "--map" in args:
        i = args.index("--map")
        mapout = args[i + 1]
        del args[i:i + 2]
    rrel, rfile, rel = args[:3]
    f = args[3] if len(args) > 3 else "main"
    a, b = funcs(rrel, rfile), funcs(rel, f)
    ka = [" ".join(i.split()[0] for i in body) for _, body in a]
    kb = [" ".join(i.split()[0] for i in body) for _, body in b]
    sm = difflib.SequenceMatcher(None, ka, kb, autojunk=False)
    fmap, dmap = {}, {}
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == "equal":
            print(f"equal  {a[i1][0]}..{a[i2-1][0]} <-> {b[j1][0]}..{b[j2-1][0]} ({i2-i1})")
            for k in range(i2 - i1):
                fmap[a[i1 + k][0]] = b[j1 + k][0]
                for x, y in zip(syms(a[i1 + k][1]), syms(b[j1 + k][1])):
                    if not x.startswith("lbl_1_rodata"):
                        dmap.setdefault(x, y)
        elif i2 - i1 + j2 - j1 < 12:
            print(op, [(n, len(x)) for n, x in a[i1:i2]], [(n, len(x)) for n, x in b[j1:j2]])
        else:
            print(op, f"ref {i2-i1} fns, target {j2-j1} fns")
    if mapout:
        json.dump({"funcs": fmap, "data": dmap}, open(mapout, "w"), indent=1)


main()
