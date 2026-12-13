# Port a sibling REL file whose bss/data names would clash: pre-renames lbl_1_bss/data to Obss_/Odata_,
# runs libport with the libmatch map, applies the data map, and renames M770->M769 (edit for other pairs).
# usage: python3 tools/portO.py src.c map.json out.c rel [FROM TO]   (e.g. M772 M774; default M770 M769)
# Functions not in the map keep their old names prefixed O (Ofn_1_X) so they cannot clash.
import json,re,sys,subprocess
src,mp,out,rel=sys.argv[1:5]
frm,to=(sys.argv[5],sys.argv[6]) if len(sys.argv)>6 else ('M770','M769')
s=open(src).read()
s=re.sub(r'\blbl_1_(bss|data)_([0-9A-F]+)\b',r'O\1_\2',s)
open('/tmp/_portsrc.c','w').write(s)
m=json.load(open(mp))
m['data']={re.sub(r'lbl_1_(bss|data)_',r'O\1_',k):v for k,v in m['data'].items()}
json.dump(m,open('/tmp/_portmap.json','w'))
print(subprocess.run([sys.executable,'tools/libport.py','/tmp/_portsrc.c','/tmp/_portmap.json',out],capture_output=True,text=True).stdout[-300:])
t=open(out).read()
for k,v in m['data'].items(): t=re.sub(r'\b'+k+r'\b',v,t)
mapped=set(m['funcs'].values())
t=re.sub(r'\bfn_1_([0-9A-F]+)\b',lambda g: g.group(0) if g.group(0) in mapped else 'O'+g.group(0),t)
t=t.replace(frm,to).replace(frm.lower(),to.lower())
open(out,'w').write(t)
