import re,glob,os
mx=int(os.environ.get('MAX','FFFFF'),16)
out=[]
for p in sorted(glob.glob('/home/claude/m732work/fn/*.c')):
    if int(os.path.basename(p)[:-2],16)>mx: continue
    L=open(p).read().split('\n')
    for i,l in enumerate(L):
        if re.match(r'^[A-Za-z][^;(]*\b(fn_1_[0-9A-F]+)\([^;]*\)\s*$',l) and i+1<len(L) and L[i+1].startswith('{') and not l.startswith(('static','asm')):
            out.append(l.strip()+';')
        elif re.match(r'^[A-Za-z][^;(]*\b(fn_1_[0-9A-F]+)\([^;]*\)\s*\{.*\}\s*$',l) and not l.startswith(('static','asm')):
            out.append(l[:l.index('{')].strip()+';')
open('/home/claude/m732work/protos.h','w').write('\n'.join(out)+'\n')
print(len(out))
