"""inl.py FILE fn newname : turn a defined function into a static inline placed before its first caller"""
import re,sys
f,n,new=sys.argv[1:4]
L=open(f).read().split('\n')
for i,l in enumerate(L):
    if re.match(r'^[A-Za-z_][^;]*\b'+n+r'\([^;]*$',l) and L[i+1].startswith('{'):
        j=i+1
        while L[j]!='}': j+=1
        body=L[i:j+1]; del L[i:j+1]; break
body[0]='static inline '+re.sub(r'\b'+n+r'\b',new,body[0])
txt='\n'.join(L)
txt=re.sub(r'^[A-Za-z_][^\n]*\b'+n+r'\([^\n]*;\n','',txt,flags=re.M)  # drop prototypes
L=txt.split('\n')
use=[i for i,l in enumerate(L) if re.search(r'\b'+n+r'\(',l)]
k=use[0]
while not (re.match(r'^[A-Za-z_]',L[k]) and not L[k].startswith('}')): k-=1
while k>0 and L[k-1].startswith('/*'): k-=1
L[k:k]=body+['']
txt='\n'.join(L); txt=re.sub(r'\b'+n+r'\b',new,txt)
open(f,'w').write(txt)
