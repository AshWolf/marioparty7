import re,glob,os,sys
rel,unit,portf=sys.argv[1:4]
def fns(p):
    out={};cur=None
    for l in open(p):
        m=re.match(r'\.fn (\w+)',l)
        if m: cur=m.group(1);out[cur]=[];continue
        if l.startswith('.endfn'): cur=None;continue
        m=re.match(r'/\* \w+ \w+  [0-9A-F ]+ \*/\s+(\S+)',l)
        if cur and m: out[cur].append(m.group(1))
    return out
tgt=fns(f'build/GP7E01/{rel}/asm/REL/{rel}/{unit}.s')
idx={}
for r in ['m727DLL','m777DLL','m781DLL','m783DLL','m716DLL','m784DLL','m702DLL','m782DLL','m756DLL','m748DLL','m701DLL','m779DLL','m711DLL','m731DLL','m708DLL']:
    for p in glob.glob(f'build/GP7E01/{r}/asm/REL/{r}/*.s'):
        u=p.split('/')[-1][:-2]
        if not os.path.exists(f'src/REL/{r}/{u}.c'): continue
        ct=open(f'src/REL/{r}/{u}.c').read()
        for k,v in fns(p).items():
            if re.search(r'^[A-Za-z][^\n;]*\b'+k+r'\(',ct,re.M):
                idx.setdefault(tuple(v),[]).append(f'{r}/{u}:{k}')
port=open(portf).read()
for k,v in tgt.items():
    if not re.search(r'^[A-Za-z][^\n;]*\b%s\([^;]*$'%k,port,re.M):
        print(k,len(v),' '.join(idx.get(tuple(v),[])[:3]))
