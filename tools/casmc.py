#!/usr/bin/env python3
"""Compact target asm: drops only the prologue and epilogue (frame setup, register
saves/restores), keeping stack loads/stores in the body (e.g. lwz r26, 0x2c(r1)).
usage: tools/casmc.py <Rel> <file> fn...
"""
import re
import subprocess
import sys

rel, f = sys.argv[1], sys.argv[2]
PRO = re.compile(r"^(mflr|stwu r1|stw r0, 0x[0-9a-f]+\(r1\)|stmw|psq_st|stfd f(1[4-9]|2\d|3[01]), |"
                 r"stw r(1[4-9]|2\d|3[01]), 0x[0-9a-f]+\(r1\)|addi r11, r1|bl _savegpr)")
EPI = re.compile(r"^(lwz r0, 0x[0-9a-f]+\(r1\)|mtlr|blr|addi r1, r1|lmw|psq_l|lfd f(1[4-9]|2\d|3[01]), |"
                 r"lwz r(1[4-9]|2\d|3[01]), 0x[0-9a-f]+\(r1\)|addi r11, r1|bl _restgpr)")
for fn in sys.argv[3:]:
    lines = subprocess.run([sys.executable, "tools/casm.py", rel, f, fn],
                           capture_output=True, text=True).stdout.splitlines()
    body = [l for l in lines if not l.startswith(".fn") and not l.startswith(".endfn")]
    i = 0
    while i < len(body) and PRO.match(body[i]):
        i += 1
    j = len(body)
    while j > i and (EPI.match(body[j - 1]) or body[j - 1].startswith(".L")):
        if body[j - 1].startswith(".L"):
            break
        j -= 1
    head = [l for l in lines if l.startswith(".fn")]
    tail = [l for l in lines if l.startswith(".endfn")]
    print("\n".join(head + body[i:j] + tail))
