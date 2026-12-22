#!/usr/bin/env python3
"""Find calls in a REL's C files that likely point at the wrong function.

usage: python3 tools/callcheck.py [REL ...]     (no arguments: every REL under src/REL)

Two checks, both cheap and source-only:
  1. no-proto: a call to fn_1_XXXX that has no prototype in the REL's headers or C files.
     MWCC accepts an implicit declaration, so a name carried over from another REL by
     libport (a function that REL has but this one does not) still builds.
  2. cross-file: a call from a shared file (lib, runtime, post, sub, math, scorebox) to an
     fn_1_ address that splits.txt puts in game.c, where the original unit's asm (from the
     last build) never names that function. That is the usual sign of a port that kept the
     reference REL's game-function names (m748 had six of these, found Dec 20).
Exit status is 1 if anything is found, so check_all can use it.
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SHARED = ("lib", "runtime", "post", "sub", "math", "scorebox")


def splits(rel):
    path = os.path.join(ROOT, "config/dll/rels", rel, "splits.txt")
    out = []
    if not os.path.exists(path):
        return out
    cur = None
    for line in open(path):
        m = re.match(r"^REL/(?:[^/]+/)?(\w+)\.c:", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"\s+\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line)
        if m and cur:
            out.append((int(m.group(1), 16), int(m.group(2), 16), cur))
    return out


def unit_of(addr, ranges):
    for lo, hi, name in ranges:
        if lo <= addr < hi:
            return name
    return None


def asm_targets(rel, unit):
    """Every function the original unit branches to or takes the address of."""
    path = os.path.join(ROOT, "build/GP7E01", rel, "asm/REL", rel, unit + ".s")
    if not os.path.exists(path):
        return set()
    return set(re.findall(r"\b(fn_1_[0-9A-F]+)\b", open(path).read()))


def check(rel):
    files = sorted(glob.glob(os.path.join(ROOT, "src/REL", rel, "*.c")))
    if not files:
        return []
    hdrs = glob.glob(os.path.join(ROOT, "include/REL", rel.split("DLL")[0].split("dll")[0].split("Dll")[0] + "*.h"))
    text = {f: open(f).read() for f in files}
    alltxt = "".join(open(h).read() for h in hdrs) + "".join(text.values())
    protos = set(re.findall(r"^[A-Za-z][^\n;(]*?\b(fn_1_[0-9A-F]+)\(", alltxt, re.M))
    ranges = splits(rel)
    found = []
    for f, s in text.items():
        unit = os.path.basename(f)[:-2]
        body = re.sub(r"/\*.*?\*/", "", s, flags=re.S)
        calls = set(re.findall(r"\b(fn_1_[0-9A-F]+)\s*\(", body))
        for c in sorted(calls):
            if c not in protos:
                found.append("%s %s: %s has no prototype" % (rel, unit, c))
                continue
            if unit in SHARED and ranges:
                target = unit_of(int(c[5:], 16), ranges)
                if target == "game" and c not in asm_targets(rel, unit):
                    found.append("%s %s: calls %s in game.c, but the original %s never does" % (rel, unit, c, unit))
    return found


def main():
    rels = sys.argv[1:] or sorted(os.listdir(os.path.join(ROOT, "src/REL")))
    found = []
    for rel in rels:
        found += check(rel)
    for line in found:
        print(line)
    sys.exit(1 if found else 0)


if __name__ == "__main__":
    main()
