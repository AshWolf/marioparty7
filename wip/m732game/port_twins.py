"""Port twin bodies into fragment files with callee/data renames from aligned asm reference lists."""
import re,sys,os
R='/home/claude/marioparty7/'
B=R+'build/GP7E01/'
def refs(rel,f):
    out={};cur=None
    for line in open(B+f'{rel}/asm/REL/{rel}/{f}.s'):
        m=re.match(r'\.fn (\S+),',line)
        if m: cur=m.group(1); out[cur]=[]; continue
        if not cur: continue
        m=re.search(r'\tbl (\S+)',line)
        if m: out[cur].append(m.group(1))
        for x in re.findall(r'(lbl_1_(?:data|bss|rodata)_[0-9A-F]+)@(?:ha|h)\b',line): out[cur].append(x)
    return out
def body(src,n):
    lines=open(src).read().split('\n')
    for i,l in enumerate(lines):
        if re.match(r'^[A-Za-z].*\b'+n+r'\(.*\)\s*\{.*\}\s*$',l): return l
        if re.match(r'^[A-Za-z].*\b'+n+r'\(.*\)\s*$',l) and i+1<len(lines) and lines[i+1].startswith('{'):
            j=i+1
            while lines[j]!='}': j+=1
            return '\n'.join(lines[i:j+1])
    return None
tg=refs('m732DLL','game')
cache={}
out=[]
for line in open(sys.argv[1]):
    n,_,src=line.split()[:3]
    rel,rest=src.split('/'); f,sn=rest.split(':')
    if (rel,f) not in cache: cache[(rel,f)]=refs(rel,f)
    sr=cache[(rel,f)].get(sn,[]); tr=tg.get(n,[])
    ren={sn:n}
    if len(sr)==len(tr):
        for a,b in zip(sr,tr):
            if a!=b: ren[a]=b
    else: print('reflist len differs',n,sn,file=sys.stderr)
    b=body(R+f'src/REL/{rel}/{f}.c',sn)
    if b is None: print('no body',n,src,file=sys.stderr); continue
    b=re.sub(r'\b(fn_1_[0-9A-F]+|lbl_1_(?:data|bss|rodata)_[0-9A-F]+)\b',lambda m:ren.get(m.group(1),m.group(1)),b)
    b=re.sub(r'\bM7\d\d_','M732_',b)
    a=n.replace('fn_1_','')
    if n=='ObjectSetup': a='0'
    open('/home/claude/m732work/fn/%05X.c'%int(a,16),'w').write('/* from %s */\n%s\n'%(src,b))
    out.append(n)
print(len(out),'written')
