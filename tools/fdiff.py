#!/usr/bin/env python3
"""Diff one function: target asm vs the compiled object (run ninja first).

Usage: python3 tools/fdiff.py <Rel> <file> <function> [-a] [-r]
  -a: print all lines; -r: ignore register numbers (find structural diffs under regalloc noise);
  -s: ignore stack offsets (sp-relative loads/stores, frame size)

  -n: also hide other symbol names in @ha/@l pairs (use when the C names bss/data differently)

Lines are compared after dropping addresses/bytes and replacing literal-pool symbols
(@123, lbl_1_rodata_XX, lbl_1_data_XX) with "@lit". Branch labels become ".L+N", the
distance in bytes to the target, so a branch to the wrong place shows as a diff. Other
symbols (bss, functions) are kept, so a swapped bss variable shows too. A clean result
means the instruction stream matches; data still needs tools/secdiff.py and the full build.
"""
import difflib
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
rel, unit, fn = sys.argv[1:4]
show_all = "-a" in sys.argv
no_regs = "-r" in sys.argv
no_stack = "-s" in sys.argv
no_names = "-n" in sys.argv
target = (ROOT / f"build/GP7E01/{rel}/asm/REL/{rel}/{unit}.s").read_text()
obj = ROOT / f"build/GP7E01/src/REL/{rel}/{unit}.o"
with tempfile.TemporaryDirectory() as td:
    out = Path(td) / "base.s"
    subprocess.run([str(ROOT / "build/tools/dtk") + (".exe" if __import__("os").name == "nt" else ""), "elf", "disasm", str(obj), str(out)],
                   check=True, capture_output=True)
    base = out.read_text()


def extract(text):
    m = re.search(rf"^\.fn {re.escape(fn)},.*?^\.endfn {re.escape(fn)}\n", text, re.S | re.M)
    if not m:
        return None
    lines = []
    for line in m.group(0).splitlines():
        mm = re.match(r"/\* [0-9A-F]+ [0-9A-F]+  (?:[0-9A-F]{2} ){4}\*/\t(.*)", line)
        if not mm:
            continue
        ins = mm.group(1)
        addr = int(line[3:11], 16)
        if no_names:
            ins = re.sub(r"\b\w+(?=@(?:ha|l)\b)", "@lit", ins)
        ins = re.sub(r"\"?@\d+\"?|(?:lbl_1_(?:rodata|data)|jumptable_1_data)_\w+|\"?\w+\$\d+\"?", "@lit", ins)
        ins = re.sub(r"\.L_([0-9A-F]+)", lambda m: ".L%+d" % (int(m.group(1), 16) - addr), ins)
        if no_stack:
            ins = re.sub(r"-?0x[0-9a-f]+\(r1\)", "S(r1)", ins)
            ins = re.sub(r"r1, -?0x[0-9a-f]+$", "r1, S", ins)
        if no_regs:
            ins = re.sub(r"\b([rf])\d+\b", r"\1N", ins)
        lines.append(ins)
    return lines


t, b = extract(target), extract(base)
if b is None:
    print(f"{fn} not in compiled object")
    sys.exit(1)
if t == b:
    print(f"{fn}: instructions match ({len(t)} lines)")
    sys.exit(0)
print(f"{fn}: target {len(t)} lines, compiled {len(b)} lines")
for line in difflib.unified_diff(t, b, "target", "compiled", n=1000 if show_all else 3,
                                 lineterm=""):
    print(line)
sys.exit(1)
