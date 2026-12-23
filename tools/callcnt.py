#!/usr/bin/env python3
"""List functions whose C body (with its static inline helpers) calls a function fewer times than
the target asm does. Usage: python3 tools/callcnt.py <Rel> <file> [lo hi] (hex addresses).
Unrolled recursion and inlined loops show up too; empty bodies and missing calls are the point.
"""
import re,subprocess,sys,os
from collections import Counter
rel,f=sys.argv[1:3]; lo=int(sys.argv[3],16) if len(sys.argv)>3 else 0; hi=int(sys.argv[4],16) if len(sys.argv)>4 else 1<<30
root=str(__import__('pathlib').Path(__file__).resolve().parent.parent)
asm=subprocess.run([__import__('sys').executable,'tools/fasm.py',rel,f,'.text'],cwd=root,capture_output=True,text=True).stdout
calls={};cur=None
for l in asm.split('\n'):
    m=re.match(r'\.fn (\S+),',l)
    if m: cur=m.group(1); calls[cur]=Counter(); continue
    m=re.search(r'\bbl (\S+)',l)
    if m and cur: calls[cur][m.group(1)]+=1
src=open(f'{root}/src/REL/{rel}/{f}.c').read()
vh=f'{root}/include/REL/{rel}_vec.h'
if os.path.exists(vh): src=open(vh).read()+'\n'+src
bodies={}
for m in re.finditer(r'^(?:static inline )?[A-Za-z][^;\n{]*?\b(\w+)\(([^;{]*)\)\s*\n\{(.*?)\n\}',src,re.S|re.M):
    bodies[m.group(1)]=m.group(3)
inl={n for n in bodies if re.search(r'^static inline[^\n]*\b'+n+r'\(',src,re.M)}
def cnt(n,d=0):
    c=Counter()
    if d>6: return c
    for x in re.findall(r'\b(\w+)\s*\(',bodies.get(n,'')):
        if x in inl: c+=cnt(x,d+1)
        else: c[x]+=1
    return c
skip=re.compile(r'^(__|_save|_rest|fn_1_F33C$|fn_1_F09C$)')
for fn,cs in calls.items():
    try: a=int(fn[5:],16)
    except: a=0
    if not (lo<=a<hi) or fn not in bodies: continue
    cc=cnt(fn)
    d=[f"{k}:{v}/{cc.get(k,0)}" for k,v in cs.items() if not skip.match(k) and k!=fn and cc.get(k,0)<v]
    if d: print(fn,' '.join(d))
