#!/usr/bin/env python3
"""OK/DIFF per function for one C file of a REL (runs tools/fdiff.py for each).

Usage: python3 tools/fchk.py <Rel> <file> [function ...]
With no functions, checks every function of the target asm file.
Rebuilds the .o first (ninja), so results are never stale.
"""
import re
import subprocess
import sys

rel, name = sys.argv[1], sys.argv[2]
fns = sys.argv[3:]
if not fns:
    path = f"build/GP7E01/{rel}/asm/REL/{rel}/{name}.s"
    fns = re.findall(r"^\.fn (\S+?),", open(path).read(), re.M)
r = subprocess.run(["ninja", f"build/GP7E01/src/REL/{rel}/{name}.o"],
                   capture_output=True, text=True)
if r.returncode:
    print("\n".join(l for l in r.stdout.splitlines() if l.startswith("#") and "mwcceppc" not in l)[:3000])
    sys.exit("build failed")
ok = 0
for fn in fns:
    out = subprocess.run([sys.executable, "tools/fdiff.py", rel, name, fn],
                         capture_output=True, text=True).stdout
    if "instructions match" in out:
        ok += 1
        print(f"{fn} OK")
    else:
        n = len([l for l in out.splitlines() if re.match(r"^[-+][a-z]", l)])
        print(f"{fn} DIFF {n}")
print(f"{ok}/{len(fns)} match")
