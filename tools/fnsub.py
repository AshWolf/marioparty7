#!/usr/bin/env python3
"""Replace text inside one function's definition only.

Usage: python3 tools/fnsub.py <file.c> <fn> <old-file> <new-file>
<old-file>/<new-file> hold the exact text to swap. Finds the definition (not a prototype)
of <fn>, asserts <old> occurs in its body, and replaces it there."""
import re
import sys

path, fn, oldf, newf = sys.argv[1:5]
src = open(path).read()
old, new = open(oldf).read(), open(newf).read()
m = re.search(r'^[A-Za-z_][\w \*]*?\b' + fn + r'\([^;]*\)\s*\n\{.*?\n\}\n', src, re.M | re.S)
assert m, 'definition not found'
body = m.group(0)
assert old in body, 'old text not in ' + fn
src = src[:m.start()] + body.replace(old, new, 1) + src[m.end():]
open(path, 'w').write(src)
