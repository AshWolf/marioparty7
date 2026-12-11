#!/usr/bin/env python3
"""Reorder top-level function definitions in a C file to match the target's address order.

usage: python3 tools/forder.py <Rel> <unit> [--check]
Reads the .fn order from build/GP7E01/<Rel>/asm/REL/<Rel>/<unit>.s and rewrites
src/REL/<Rel>/<unit>.c. Only text between the first and last function is touched; any
non-blank text between two functions (data, comments) makes the tool stop.
"""
import re, sys

def main():
    rel, unit = sys.argv[1], sys.argv[2]
    check = '--check' in sys.argv
    asm = open(f'build/GP7E01/{rel}/asm/REL/{rel}/{unit}.s').read()
    order = re.findall(r'^\.fn (\S+),', asm, re.M)
    path = f'src/REL/{rel}/{unit}.c'
    src = open(path).read()
    # find top-level function definitions: a line at column 0 that ends with ')' followed by '{' at column 0
    pat = re.compile(r'^[A-Za-z_][^\n;=]*?\b(\w+)\s*\([^;{]*\)\s*\n\{', re.M)
    funcs = []
    for m in pat.finditer(src):
        start = m.start()
        # include a preceding pragma/comment line block directly attached? keep simple
        depth = 0; i = m.end() - 1
        while True:
            c = src[i]
            if c == '{': depth += 1
            elif c == '}':
                depth -= 1
                if depth == 0: break
            i += 1
        end = i + 1
        funcs.append((m.group(1), start, end))
    # one-line functions like "void f(void) { }"
    for m in re.finditer(r'^[A-Za-z_][^\n;=]*?\b(\w+)\s*\([^;{\n]*\)\s*\{[^\n]*\}\s*$', src, re.M):
        funcs.append((m.group(1), m.start(), m.end()))
    funcs.sort(key=lambda f: f[1])
    for a, b in zip(funcs, funcs[1:]):
        gap = src[a[2]:b[1]]
        if gap.strip():
            sys.exit(f'non-blank text between {a[0]} and {b[0]}: {gap.strip()[:80]!r}')
    names = [f[0] for f in funcs]
    missing = [n for n in names if n not in order]
    if missing:
        sys.exit(f'functions not in target asm: {missing}')
    want = sorted(funcs, key=lambda f: order.index(f[0]))
    if [f[0] for f in want] == names:
        print('already in order'); return
    if check:
        print('out of order'); sys.exit(1)
    body = '\n\n'.join(src[f[1]:f[2]] for f in want)
    out = src[:funcs[0][1]] + body + src[funcs[-1][2]:]
    open(path, 'w').write(out)
    print('reordered', len(want), 'functions')

main()
