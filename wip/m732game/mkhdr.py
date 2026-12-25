import re,json,sys
src,mapf,out=sys.argv[1:4]
mp=json.load(open(mapf)); fm=dict(mp['funcs']); fm.update(mp['data'])
fm.update({'fn_1_709C':'fn_1_15930',
'fn_1_2CC':'fn_1_2384','fn_1_380':'fn_1_2398','fn_1_2D58':'fn_1_4CC0','fn_1_2CC8':'fn_1_91E4',
'fn_1_247A0':'fn_1_271C4','fn_1_24974':'fn_1_27398'})
outl=[];dropped=0
for l in open(src).read().split('\n'):
    m=re.match(r'^[A-Za-z_].*?\b(fn_1_[0-9A-F]+)\(',l)
    if m and l.rstrip().endswith(';'):
        n=m.group(1)
        if n not in fm: dropped+=1; continue
        l=re.sub(r'\b'+n+r'\b',fm[n],l)
        outl.append(l); continue
    l=re.sub(r'\b(fn_1_[0-9A-F]+|lbl_1_(?:data|bss|rodata)_[0-9A-F]+)\b',lambda m:fm.get(m.group(1),m.group(1)),l)
    outl.append(l)
t='\n'.join(outl).replace('M777','M732').replace('m777','m732')
open(out,'w').write(t)
print('dropped protos',dropped)
