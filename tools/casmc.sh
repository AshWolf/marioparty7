#!/bin/sh
# Compact target asm (no prologue/epilogue or r14-r31/f14-f31 spills).
# usage: tools/casmc.sh <Rel> <file> fn...
rel=$1; f=$2; shift 2
cd "$(dirname "$0")/.."
for x in "$@"; do python3 tools/casm.py $rel $f $x | grep -vE "^(mflr|mtlr|blr|stwu r1|addi r1, r1)|^(stw|lwz) r(1[4-9]|2[0-9]|3[01]), 0x[0-9a-f]+\(r1\)$|^(stfd|lfd) f(1[4-9]|2[0-9]|3[01]), 0x[0-9a-f]+\(r1\)$|^psq_|_savegpr|_restgpr|^addi r11, r1"; done
