import subprocess,sys,re
rel=sys.argv[1]; starts=[(a.split('=')[0],int(a.split('=')[1],16)) for a in sys.argv[2:]]
root='/home/claude/marioparty7'
out=subprocess.run(['python3','tools/datamap.py',rel,'main'],capture_output=True,text=True,cwd=root).stdout.splitlines()
sp=open(f'{root}/config/dll/rels/{rel}/splits.txt').read()
m=re.search(r'REL/%s/main.c:\n\t.text\s+start:0x(\w+) end:0x(\w+)\n\t.rodata\s+start:0x(\w+) end:0x(\w+)\n\t.data\s+start:0x(\w+) end:0x(\w+)\n\t.bss\s+start:0x(\w+) end:0x(\w+)\n'%rel,sp)
tend,rend,dend,bend=int(m.group(2),16),int(m.group(4),16),int(m.group(6),16),int(m.group(8),16)
starts.append(('END',tend))
def fileof(a):
    for i in range(len(starts)-1):
        if starts[i][1]<=a<starts[i+1][1]: return i
own={}
for l in out:
    p=l.split()
    if not p or not p[0].startswith('fn_1_'): continue
    f=fileof(int(p[0][5:],16))
    if f is None: continue
    for s in p[1:]: own.setdefault(s,set()).add(f)
res={}
for kind,end in (('r',rend),('d',dend)):
    items=sorted((int(k[1:],16),v) for k,v in own.items() if k[0]==kind)
    firsts={}
    bad=[]
    last=-1
    for a,v in items:
        f=min(v)
        if len(v)>1 or f<last: bad.append((hex(a),sorted(v)))
        last=max(last,f)
        firsts.setdefault(f,a)
    if bad: print(kind,'non-monotonic/shared',bad)
    res[kind]=firsts
txt=''
n=len(starts)-1
for i in range(n):
    name,ts=starts[i]; te=starts[i+1][1]
    def rng(kind,end):
        f=res[kind]
        s=0 if i==0 else f.get(i)
        if s is None: return None
        e=end
        for j in range(i+1,n):
            if j in f: e=f[j]; break
        return s,e
    txt+=f'REL/{rel}/{name}.c:\n\t.text       start:0x{ts:08X} end:0x{te:08X}\n'
    r=rng('r',rend)
    if r and r[0]!=r[1]: txt+=f'\t.rodata     start:0x{r[0]:08X} end:0x{r[1]:08X}\n'
    d=rng('d',dend)
    if d and d[0]!=d[1]: txt+=f'\t.data       start:0x{d[0]:08X} end:0x{d[1]:08X}\n'
    if i==0: txt+=f'\t.bss        start:0x00000000 end:0x{bend:08X}\n'
    txt+='\n'
print(txt)
if '--write' in sys.argv[0:0] or os.environ.get('W') if False else False: pass
open('/tmp/split_'+rel+'.txt','w').write(txt)
