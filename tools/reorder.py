#!/usr/bin/env python3
"""Sort a REL source file's top-level blocks by function address, so .text/.rodata order follows the target.

Usage: python3 tools/reorder.py <file.c> [first_fn]
Everything before the first function definition (or first_fn) is kept as the head. After it, each
top-level block (a function, a static inline, a typedef, a data definition) is split off. Functions
named fn_1_XXXX sort by XXXX. Static inlines and typedefs move to the end of the head (they emit no
code). Any other block (data) stays glued to the function that follows it, so place data right
before its first user before running this. Comments directly above a block move with it.
"""
import re, sys
path = sys.argv[1]
src = open(path).read()
lines = src.split('\n')
# find block starts: a non-indented, non-empty line that is not '}' and not a preprocessor/comment continuation
starts = []
depth = 0
i = 0
blocks = []  # (start, end) line ranges of top-level statements
cur = None
for idx, l in enumerate(lines):
    if depth == 0 and cur is None:
        if l.strip() == '':
            continue
        cur = idx
    depth += l.count('{') - l.count('}')
    if depth == 0 and cur is not None:
        s = l.rstrip()
        if s.endswith('}') or s.endswith(';') or s.startswith('#'):
            blocks.append((cur, idx))
            cur = None
assert cur is None, 'unterminated block'
fnre = re.compile(r'^[A-Za-z][^;=]*\bfn_1_([0-9A-F]+)\s*\(')
def kind(b):
    t = lines[b[0]]
    if t.startswith('#') or t.startswith('extern') or t.startswith('/*') or t.startswith('//'):
        return 'head'
    if t.startswith('static inline') or t.startswith('typedef'):
        return 'inl'
    m = fnre.match(t)
    if m and '{' in '\n'.join(lines[b[0]:b[1]+1]) and not lines[b[1]].rstrip().endswith(';'):
        return 'fn'
    if m and lines[b[1]].rstrip().endswith(';') and '{' not in lines[b[0]]:
        return 'head'  # prototype
    return 'data'
head, inl, units, pend = [], [], [], []
seen_fn = False
for b in blocks:
    k = kind(b)
    text = '\n'.join(lines[b[0]:b[1]+1])
    if k == 'fn':
        seen_fn = True
        addr = int(fnre.match(lines[b[0]]).group(1), 16)
        units.append((addr, '\n\n'.join(pend + [text])))
        pend = []
    elif k == 'inl':
        inl.append(text)
    elif k == 'head' and not seen_fn:
        head.append(text)
    elif k == 'head':
        head.append(text)
    else:
        if seen_fn:
            pend.append(text)
        else:
            head.append(text)
assert not pend, 'data after the last function: ' + pend[0][:60]
units.sort()
out = '\n\n'.join(head + inl + [u[1] for u in units]) + '\n'
open(path, 'w').write(out)
print(len(units), 'functions,', len(inl), 'inlines/typedefs moved to head')
