# For each m781 game fn, find exact-mnemonic twins in (rel,file) pairs whose C defines the fn.
import sys,glob,re,os
sys.path.insert(0,'/home/claude/marioparty7/tools')
import libplan
R='/home/claude/marioparty7/'
B=R+'build/GP7E01/'
tgt=libplan.funcs([B+'m732DLL/asm/REL/m732DLL/game.s'])
prefer=['m727DLL','m708DLL','m731DLL','m711DLL','m781DLL','m783DLL','m716DLL','m777DLL','m756DLL','m779DLL','m784DLL','m748DLL','m702DLL','m782DLL','m701DLL']
idx={}
for rel in prefer:
    for p in sorted(glob.glob(B+rel+'/asm/REL/'+rel+'/*.s')):
        f=os.path.basename(p)[:-2]
        pass
        c=R+'src/REL/'+rel+'/'+f+'.c'
        if not os.path.exists(c): continue
        ct=open(c).read()
        for a,n,k in libplan.funcs([p]):
            if re.search(r'^[A-Za-z][^\n;]*\b'+n+r'\(',ct,re.M):
                idx.setdefault(k,[]).append((rel,f,n))
for a,n,k in tgt:
    h=idx.get(k)
    if h: print(n,len(k.split()),'%s/%s:%s'%h[0])
