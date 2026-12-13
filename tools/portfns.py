#!/usr/bin/env python3
"""Print sibling-REL function bodies with renames from a libport/callmap map.json (funcs + data).
Usage: python3 tools/portfns.py <sibling.c> <map.json> fn... > out.c  (then paste into the new file)"""
import re,sys,json
# extract.py src.c map.json fn1 fn2 ... -> prints function bodies (renamed) to stdout
src,mp=sys.argv[1:3]; names=sys.argv[3:]
t=open(src).read(); m=json.load(open(mp)); ren=dict(m['funcs']); ren.update(m['data'])
lines=t.split('\n'); out=[]
for n in names:
    # find definition line
    idx=None
    for i,l in enumerate(lines):
        if re.match(r'^[A-Za-z].*\b'+n+r'\(.*\)\s*\{.*\}\s*$',l):
            idx=i;break
        if re.match(r'^[A-Za-z].*\b'+n+r'\(.*\)\s*$',l) and i+1<len(lines) and lines[i+1].startswith('{'):
            idx=i;break
    assert idx is not None, n
    if lines[idx].rstrip().endswith('}'):
        out.append(lines[idx]); continue
    j=idx+1
    while lines[j]!='}': j+=1
    out.append('\n'.join(lines[idx:j+1]))
s='\n\n'.join(out)
s=re.sub(r'\b(fn_1_\w+|lbl_1_(?:bss|data)_\w+)\b',lambda mm: ren.get(mm.group(1),mm.group(1)),s)
s=s.replace('M770','M771')
print(s)
