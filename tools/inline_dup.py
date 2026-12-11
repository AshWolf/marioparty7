#!/usr/bin/env python3
"""Split non-static `inline` functions into an out-of-line copy plus a static inline twin.

Usage: python3 tools/inline_dup.py <file.c> fn [fn...]

MWCC (-inline noauto, C) emits a non-static `inline` function only when a call to it
comes before its definition. When the target has the function out-of-line AND inlined
into later callers, this rewrites `inline T fn(...) {...}` as a plain definition followed
by `static inline T fn_i(...) {...}`, and points every later call at fn_i.
"""
import re
import sys

path, fns = sys.argv[1], sys.argv[2:]
t = open(path).read()
for fn in fns:
    m = re.search(r"\ninline ([^\n]*?)\b" + fn + r"\(([^\n]*)\)\n\{", t)
    if not m:
        sys.exit(f"{fn}: no `inline` definition found")
    start = m.start() + 1
    end = t.index("\n}\n", m.end()) + 3
    body = t[start:end]
    twin = "\nstatic " + body.replace(fn + "(", fn + "_i(", 1)
    t = t[:start] + body[len("inline "):] + twin + t[end:].replace(fn + "(", fn + "_i(")
open(path, "w").write(t)
