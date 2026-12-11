import sys,re
rel=sys.argv[1]; root='/home/claude/marioparty7'
new=open(f'/tmp/split_{rel}.txt').read()
p=f'{root}/config/dll/rels/{rel}/splits.txt'; t=open(p).read()
i=t.index(f'REL/{rel}/main.c:'); j=t.index(f'REL/{rel}/runtime.c:')
open(p,'w').write(t[:i]+new+t[j:])
names=re.findall(rf'REL/{rel}/(\w+)\.c:',new)
c=open(f'{root}/configure.py').read()
k0=c.index(f'"{rel}"'); j=c.index(f'REL/{rel}/main.c',k0); k=c.index('\n',j)
line=c[c.rindex('\n',0,j)+1:k]
add=''.join('\n'+line.replace('main.c',f'{n}.c') for n in names if n!='main')
c=c[:k]+add+c[k:]
open(f'{root}/configure.py','w').write(c)
for n in names:
    if n!='main': open(f'{root}/src/REL/{rel}/{n}.c','w').write('#include "game/object.h"\n')
print(names)
