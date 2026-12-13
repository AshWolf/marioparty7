#!/usr/bin/env python3
"""Insert C functions into a source file in address order.

Usage: python3 tools/insfn.py <file.c> <snippet.c>
The snippet holds one or more function definitions named fn_1_XXXX (static inline helpers
may sit before them and travel with the next function). Each goes right before the first
existing top-level definition with a higher address, or at the end. A definition that
already exists with the same name is replaced, and so is any static inline helper the
snippet redefines. Run tools/addprotos.py afterwards if new
callees need prototypes."""
import re
import sys

DEF = re.compile(r'^(?:[A-Za-z_][\w \*]*?)\b(fn_1_([0-9A-F]+))\([^;]*\)\s*$', re.M)


def chunks(text):
    """Split a snippet into (addr, name, code) pieces, keeping leading helpers attached."""
    out = []
    pos = 0
    for m in DEF.finditer(text):
        body = text.index('\n}\n', m.end()) + 3
        out.append((int(m.group(2), 16), m.group(1), text[pos:body]))
        pos = body
    return out


def main():
    path, snip = sys.argv[1:3]
    src = open(path).read()
    for addr, name, code in chunks(open(snip).read()):
        # drop existing static inline helpers that the snippet redefines
        for h in re.findall(r'^static inline [\w \*]*?\b(\w+)\(', code, re.M):
            src = re.sub(r'^static inline [\w \*]*?\b' + h + r'\([^;]*\)\s*\n\{.*?\n\}\n\n?', '', src, flags=re.M | re.S)
        old = re.search(r'^[A-Za-z_][\w \*]*?\b' + name + r'\([^;]*\)\s*\n\{.*?\n\}\n', src, re.M | re.S)
        if old:
            src = src[:old.start()] + code.strip('\n') + '\n' + src[old.end():]
            continue
        best = None
        for m in DEF.finditer(src):
            if src[m.end():m.end() + 2].lstrip().startswith('{') and int(m.group(2), 16) > addr:
                best = m.start()
                break
        if best is None:
            src = src.rstrip('\n') + '\n\n' + code.strip('\n') + '\n'
        else:
            src = src[:best] + code.strip('\n') + '\n\n' + src[best:]
    open(path, 'w').write(src)


if __name__ == '__main__':
    main()
