import re,glob,sys
src=''.join(open(f).read() for f in sorted(glob.glob('/home/claude/work/gsrc737/s*.c')))
src=re.sub(r'#if 0.*?#endif','',src,flags=re.S)
fns=re.findall(r'^\.fn (\S+?),',open('/home/claude/marioparty7/build/GP7E01/m737DLL/asm/REL/m737DLL/game.s').read(),re.M)
hdr=open('/home/claude/marioparty7/include/REL/m737DLL.h').read()
defs={}
for m in re.finditer(r'^((?:[A-Za-z_][\w ]*?[\s*]+)(fn_1_[0-9A-F]+|ObjectSetup)\([^;{]*?\))\s*\{',src,re.M):
    if m.group(1).startswith('static'): continue
    defs[m.group(2)]=m.group(1)
ret=dict(l.rstrip('\n').split(' ',1) for l in open('/home/claude/work/gsrc737/stubret.txt') if l.strip())
decl=set(m.group(1) for m in re.finditer(r'^[A-Za-z_][^;{(\n]*?\b(fn_1_[0-9A-F]+)\([^;{]*\);',src,re.M))
out=[]
for f in fns:
    if re.search(r'\b%s\('%f,hdr): continue
    if f in decl and f not in defs: continue
    if f in defs: out.append(defs[f]+';')
    else: out.append("%s %s();"%(ret.get(f,"void *"),f))
open('/home/claude/work/gsrc737/protos.inc','w').write('\n'.join(out)+'\n')
