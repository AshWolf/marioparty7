#!/usr/bin/env python3
"""Try optimization flag sets on one REL source file and report fchk results for each.
Usage: tools/optlevel.py <Rel> <file> ["-O1,p" "1.2.5n:-O2,p -schedule off" ...]
(prefix VER: picks build/compilers/GC/VER; default 1.3.2)
Compiles src/REL/<Rel>/<file>.c with the build's flags (from build.ninja) but with the
-O level replaced, writes the object where ninja puts it, runs tools/fchk.py, then
re-runs ninja so the build is back to normal."""
import re, subprocess, sys
rel, f = sys.argv[1], sys.argv[2]
cands = sys.argv[3:] or ["-O1,p", "-O2,p -schedule off", "-O3,p -schedule off", "-O4,p -schedule off", "-O4,p"]
obj = f"build/GP7E01/src/REL/{rel}/{f}.o"
ninja = open("build.ninja").read()
m = re.search(r"build " + re.escape(obj) + r": mwcc\S* (\S+).*?\n((?:  .*\n)+)", ninja)
block = m.group(2).replace("$\n", "")
cflags = re.search(r"cflags = (.*)", block).group(1)
cflags = re.sub(r"\s+", " ", cflags)
base = cflags.split(" -O4,p ", 1)
head = base[0] + " -O4,p"
tail = re.sub(r"-O\d,\w|-O\d|-schedule \w+", "", base[1])
for c in cands:
    ver = "1.3.2"
    if ":" in c:
        ver, c = c.split(":", 1)
    cmd = f"build/tools/wibo build/tools/sjiswrap.exe build/compilers/GC/{ver}/mwcceppc.exe {head} {tail} {c} -c src/REL/{rel}/{f}.c -o {obj}"
    r = subprocess.run(cmd, shell=True, capture_output=True, text=True)
    if r.returncode:
        print(c, "COMPILE ERROR", r.stdout[-500:]); continue
    out = subprocess.run(["python3", "tools/fchk.py", rel, f], capture_output=True, text=True).stdout
    tot = sum(int(x) for x in re.findall(r"DIFF (\d+)", out))
    print(f"{ver:6} {c:24} {out.strip().splitlines()[-1]}  total diff lines {tot}")
subprocess.run("ninja >/dev/null 2>&1", shell=True)
