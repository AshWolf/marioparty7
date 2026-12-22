#!/usr/bin/env python3
"""Plan the library port for a new engine (C++) REL before writing any code.

usage: python3 tools/libplan.py <Rel> [RefRel ...]
       (default refs: every REL with a src/REL/<rel>/lib.c)

Reads the target's asm from the last build (split or not) and each reference's lib.s, keys
every function by its mnemonic sequence, and reports, for each reference, how many target
functions have an identical twin there, plus the target address ranges those twins cover.
Use it to pick the reference for tools/libmatch.py + libport.py and to see what will be left
to graft or write. It writes nothing and prints names only.
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def funcs(paths):
    out = []
    for p in paths:
        cur, body, addr = None, [], None
        for line in open(p):
            m = re.match(r"\.fn (\S+),", line)
            if m:
                cur, body, addr = m.group(1), [], None
                continue
            if line.startswith(".endfn") and cur:
                out.append((addr, cur, " ".join(body)))
                cur = None
                continue
            m = re.match(r"/\* ([0-9A-F]{8}) [0-9A-F]+  (?:[0-9A-F]{2} ){4}\*/\t(\S+)", line)
            if m and cur:
                if addr is None:
                    addr = int(m.group(1), 16)
                body.append(m.group(2))
    return sorted(x for x in out if x[0] is not None)


def target_asm(rel):
    base = os.path.join(ROOT, "build/GP7E01", rel, "asm")
    split = glob.glob(os.path.join(base, "REL", rel, "*.s"))
    return split or glob.glob(os.path.join(base, "auto_*_text.s"))


def ranges(addrs):
    out, start, prev = [], None, None
    for a in addrs:
        if start is None:
            start = prev = a
        elif a - prev > 0x400:
            out.append((start, prev))
            start = a
        prev = a
    if start is not None:
        out.append((start, prev))
    return out


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(1)
    rel = sys.argv[1]
    refs = sys.argv[2:] or sorted(os.path.basename(os.path.dirname(p))
                                  for p in glob.glob(os.path.join(ROOT, "src/REL/*/lib.c")))
    tgt = funcs(target_asm(rel))
    if not tgt:
        print("no asm for %s; run ninja first" % rel)
        sys.exit(1)
    print("%s: %d functions" % (rel, len(tgt)))
    covered = {}
    rows = []
    for ref in refs:
        if ref == rel:
            continue
        lib = os.path.join(ROOT, "build/GP7E01", ref, "asm/REL", ref, "lib.s")
        if not os.path.exists(lib):
            continue
        keys = {}
        for _, name, key in funcs([lib]):
            if len(key.split()) >= 4:
                keys.setdefault(key, name)
        hits = [(a, n) for a, n, k in tgt if k in keys]
        for a, n in hits:
            covered.setdefault(a, ref)
        rows.append((len(hits), ref, hits))
    for n, ref, hits in sorted(rows, reverse=True):
        rs = ", ".join("%X-%X" % r for r in ranges([a for a, _ in hits])[:6])
        print("  %-9s %4d twins  %s" % (ref, n, rs))
    print("any reference: %d of %d functions have a twin" % (len(covered), len(tgt)))


if __name__ == "__main__":
    main()
