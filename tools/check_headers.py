#!/usr/bin/env python3
"""Syntax- and type-check the game headers without the Metrowerks compiler.

Each header under include/game (plus humath.h, msm.h and gsapi.h) is compiled on
its own, and then all of them together, with clang targeting 32-bit big-endian
PowerPC. Metrowerks-only inline asm blocks are stripped first, since clang can't
parse them. This catches missing types, missing includes and conflicting
declarations; it says nothing about matching, which needs the real compiler.

Usage: python tools/check_headers.py [header ...]   (needs clang on PATH)
"""
import os
import re
import subprocess
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
INC = os.path.join(ROOT, "include")
DEFINES = ["-DMUSY_TARGET=MUSY_TARGET_DOLPHIN"]
TARGET = ["-target", "powerpc-unknown-eabi"]

# Metrowerks intrinsics that clang doesn't know about.
PRELUDE = (
    "double __frsqrte(double); double __fabs(double); float __fabsf(float);"
    "double __fnabs(double); int __cntlzw(unsigned int); double __fsel(double, double, double);"
    "void __dcbz(void *, int); void __dcbf(void *, int); void __dcbst(void *, int);"
    "void __dcbt(void *, int); void __sync(void); unsigned int __lhbrx(void *, int);"
    "unsigned int __lwbrx(void *, int); void __sthbrx(unsigned short, void *, int);"
    "void __stwbrx(unsigned int, void *, int); int __abs(int);\n"
)
ASM_BLOCK = re.compile(r"\b(asm|__asm__|__asm)\s*(volatile\s*)?\{")


def strip_asm(src: str) -> str:
    out = []
    i = 0
    while True:
        m = ASM_BLOCK.search(src, i)
        if not m:
            out.append(src[i:])
            break
        out.append(src[i:m.start()])
        j = m.end()
        depth = 1
        while depth:
            depth += {"{": 1, "}": -1}.get(src[j], 0)
            j += 1
        out.append(";")
        i = j
    return re.sub(r"\basm\s+(?=[A-Za-z_])", "", "".join(out))


def check(code: str) -> list:
    pre = subprocess.run(
        ["clang", *TARGET, "-E", "-P", "-std=gnu99", *DEFINES, "-nostdinc", "-ffreestanding", "-I", INC, "-x", "c", "-"],
        input=code, capture_output=True, text=True,
    )
    if pre.returncode:
        return [line for line in pre.stderr.splitlines() if "error" in line]
    res = subprocess.run(
        ["clang", *TARGET, "-fsyntax-only", "-std=gnu99", *DEFINES, "-ffreestanding", "-fdeclspec", "-w",
         "-ferror-limit=10", "-x", "c", "-"],
        input=PRELUDE + strip_asm(pre.stdout), capture_output=True, text=True,
    )
    return [line for line in res.stderr.splitlines() if "error" in line]


def main() -> None:
    headers = sys.argv[1:]
    if not headers:
        for d, _, files in os.walk(os.path.join(INC, "game")):
            headers += [os.path.relpath(os.path.join(d, f), INC).replace(os.sep, "/") for f in files if f.endswith(".h")]
        headers = sorted(headers) + ["humath.h", "msm.h", "gsapi.h"]
    failed = 0
    for h in headers:
        errors = check(f'#include "{h}"\n')
        if errors:
            failed += 1
            print(f"== {h}")
            print("\n".join("   " + e for e in errors[:5]))
    errors = check("".join(f'#include "{h}"\n' for h in headers))
    if errors:
        failed += 1
        print("== all headers together")
        print("\n".join("   " + e for e in errors[:5]))
    print(f"{len(headers)} headers checked, {failed} failed")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
