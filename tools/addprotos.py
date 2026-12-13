#!/usr/bin/env python3
"""Add prototypes for every function defined in a REL source file to the REL's header.

Usage: python3 tools/addprotos.py <Rel> <file> [header]
Header defaults to include/REL/<Rel>.h. A prototype already present (same function name)
is replaced, so the definition is the source of truth. Prototypes go just before the
final #endif. Use it after porting a file from a sibling REL with libport.
"""
import re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
rel, f = sys.argv[1], sys.argv[2]
hp = Path(sys.argv[3]) if len(sys.argv) > 3 else ROOT / f'include/REL/{rel}.h'
src = (ROOT / f'src/REL/{rel}/{f}.c').read_text()
h = hp.read_text()
defs = re.findall(r'^((?:[A-Za-z_][\w ]*?[\s*]+)(fn_1_[0-9A-F]+)\([^;{]*?\))\s*\{', src, re.M)
added = []
for proto, name in defs:
    if proto.startswith('static'):
        continue
    proto = ' '.join(proto.split()) + ';'
    h, n = re.subn(r'^[^\n;]*\b%s\([^;]*\);\n' % name, '', h, flags=re.M)
    i = h.rindex('#endif')
    h = h[:i] + proto + '\n' + h[i:]
    added.append(name)
hp.write_text(h)
print('prototypes:', ' '.join(added))
