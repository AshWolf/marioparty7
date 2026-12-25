"""graft.py REL UNIT PORT OUT twins.txt drop.txt renames.json
Drop listed functions from PORT, apply extra renames, graft twin bodies (aligned call/data refs) in address order."""
import re,sys,json,os
R='/home/claude/marioparty7/'; B=R+'build/GP7E01/'
rel,unit,port,outf,twf,dropf,renf=sys.argv[1:8]
pre=rel.replace('DLL','').upper()
def refs(r,f):
    out={};cur=None
    for line in open(B+f'{r}/asm/REL/{r}/{f}.s'):
        m=re.match(r'\.fn (\S+),',line)
        if m: cur=m.group(1); out[cur]=[]; continue
        if not cur: continue
        m=re.search(r'\tbl (\S+)',line)
        if m: out[cur].append(m.group(1))
        for x in re.findall(r'(lbl_1_(?:data|bss|rodata)_[0-9A-F]+)@(?:ha|h|sda21)\b',line): out[cur].append(x)
    return out
def span(lines,n):
    for i,l in enumerate(lines):
        if re.match(r'^[A-Za-z_].*\b'+n+r'\([^;]*$',l) and not l.lstrip().startswith('//'):
            if l.rstrip().endswith('}'): return i,i
            j=i+1
            while j<len(lines) and not lines[j].startswith('{'): j+=1
            if j-i>3: continue
            while lines[j]!='}': j+=1
            return i,j
    return None
lines=open(port).read().split('\n')
ren=json.load(open(renf)) if os.path.exists(renf) else {}
# drop
for n in open(dropf).read().split():
    s=span(lines,n)
    if not s: print('drop: not found',n); continue
    i,j=s
    while i>0 and lines[i-1].startswith('static') is False and lines[i-1].strip()=='' : break
    del lines[i:j+1]
txt='\n'.join(lines)
txt=re.sub(r'\b(fn_1_[0-9A-F]+|lbl_1_(?:data|bss|rodata)_[0-9A-F]+)\b',lambda m:ren.get(m.group(1),m.group(1)),txt)
lines=txt.split('\n')
tg=refs(rel,unit); cache={}
for line in open(twf):
    p=line.split()
    if len(p)<3: continue
    n,src=p[0],p[2]
    r,rest=src.split('/'); f,sn=rest.split(':')
    if (r,f) not in cache: cache[(r,f)]=refs(r,f)
    sr=cache[(r,f)].get(sn,[]); tr=tg.get(n,[])
    rmap={sn:n}
    if len(sr)==len(tr):
        for a,b in zip(sr,tr):
            if a!=b: rmap[a]=b
    else: print('reflist len differs',n,sn)
    sl=open(R+f'src/REL/{r}/{f}.c').read().split('\n')
    s=span(sl,sn)
    if not s: print('no body',n,src); continue
    body='\n'.join(sl[s[0]:s[1]+1])
    body=re.sub(r'\b(fn_1_[0-9A-F]+|lbl_1_(?:data|bss|rodata)_[0-9A-F]+)\b',lambda m:rmap.get(m.group(1),m.group(1)),body)
    body=re.sub(r'\bM7\d\d_',pre+'_',body)
    body='/* from %s */\n%s\n'%(src,body)
    a=int(n[5:],16)
    # insert before the first defined fn with a higher address
    best=None
    for i,l in enumerate(lines):
        m=re.match(r'^[A-Za-z_][^;]*\bfn_1_([0-9A-F]+)\([^;]*$',l)
        if m and int(m.group(1),16)>a and (lines[i+1].startswith('{') or l.rstrip().endswith('}')):
            best=i;break
    if best is None: lines+=body.split('\n')
    else:
        while best>0 and lines[best-1].startswith('/*'): best-=1
        lines[best:best]=body.split('\n')
open(outf,'w').write('\n'.join(lines))
print('ok')
