"""pick.py FILE NAME... : print typedef struct / static inline blocks defining NAME"""
import re,sys
t=open(sys.argv[1]).read().split('\n')
for name in sys.argv[2:]:
    found=False
    for i,l in enumerate(t):
        if re.match(r'^typedef struct \w+ \{',l) or re.match(r'^typedef union',l):
            j=i
            while not t[j].startswith('}'): j+=1
            if re.match(r'^\}\s*'+name+r'\s*;',t[j]):
                print('\n'.join(t[i:j+1]));print();found=True;break
        if re.match(r'^static inline .*\b'+name+r'\(',l):
            j=i
            while t[j]!='}': j+=1
            print('\n'.join(t[i:j+1]));print();found=True;break
        if re.match(r'^typedef .*\b'+name+r';',l): print(l);print();found=True;break
    if not found: print('/* MISSING',name,'*/',file=sys.stderr)
