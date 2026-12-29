import re,glob
frags=sorted(glob.glob('/home/claude/work/gsrc737/s*.c'),key=lambda f:int(re.search(r's(\d+)\.c$',f).group(1)))
types=[];rest=[]
pat=re.compile(r'^(typedef struct \w+ \{.*?^\} \w+;\n|struct \w+ \{.*?^\};\n|typedef struct \w+ \w+;\n|typedef \w+ \(\*\w+\)\([^;]*\);\n)',re.M|re.S)
for f in frags:
    t=open(f).read()
    for m in pat.finditer(t): types.append(m.group(1))
    rest.append(pat.sub('',t))
out=open('/home/claude/work/gsrc737/head.c').read()+'\n/* ---- game types ---- */\n\n'+'\n'.join(types)+'\n/* ---- prototypes ---- */\n'+open('/home/claude/work/gsrc737/protos.inc').read()+''.join(rest)
open('/home/claude/marioparty7/src/REL/m737DLL/game.c','w').write(out)
