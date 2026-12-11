#!/usr/bin/env python3
"""Try every order of a run of local declarations and keep the best one.

Usage: python3 tools/permute.py <Rel> <file> <start-line> <count> <fn> [fn...]

<start-line> is the 1-based line of the first declaration in src/REL/<Rel>/<file>.c,
<count> how many consecutive lines to permute (keep it <= 6). Each order is built and
scored with tools/fchk.py on the given functions (sum of DIFF counts); the best order is
written back and rebuilt. Register and stack-slot choices in MWCC depend on declaration
order in ways that are hard to predict, so this is faster than guessing.
"""
import itertools
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
rel, unit, start, count = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
fns = sys.argv[5:]
path = ROOT / f"src/REL/{rel}/{unit}.c"
lines = path.read_text().splitlines(keepends=True)
block = lines[start - 1:start - 1 + count]


OBJ = f"build/GP7E01/src/REL/{rel}/{unit}.o"


def score():
    # Build only this object (about 10x faster than a full ninja run).
    if subprocess.run(["ninja", OBJ], cwd=ROOT, capture_output=True).returncode:
        return 10**9
    out = subprocess.run([sys.executable, str(ROOT / "tools/fchk.py"), rel, unit, *fns],
                         cwd=ROOT, capture_output=True, text=True).stdout
    return sum(int(n) for n in re.findall(r"DIFF (\d+)", out))


best = None
for perm in itertools.permutations(block):
    lines[start - 1:start - 1 + count] = list(perm)
    path.write_text("".join(lines))
    s = score()
    print(s, " | ".join(l.strip() for l in perm), flush=True)
    if best is None or s < best[0]:
        best = (s, list(perm))
    if s == 0:
        break
lines[start - 1:start - 1 + count] = best[1]
path.write_text("".join(lines))
subprocess.run(["ninja"], cwd=ROOT, capture_output=True)
print("best:", best[0], " | ".join(l.strip() for l in best[1]))
