#!/usr/bin/env python3
"""Print a file's .data section as C definitions, in target order.

Usage: python3 tools/datagen.py <Rel> <file> [--over FILE]

Strings (.string or ASCII packed in .4byte) become `char NAME[] = "..."`, objects that are
only pointers become `char *NAME[] = {...}` (or a scalar `char *NAME = x;` for one pointer).
Anything else prints as a TODO comment with its words; give it a real definition in the
--over file: a line replaces the object named by its first lbl_1_data_XXX; write a literal
\\n in the line to add unreferenced objects (padding words) right after it.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def objects(rel, unit):
    s = (ROOT / f"build/GP7E01/{rel}/asm/REL/{rel}/{unit}.s").read_text().splitlines()
    sec = None
    out = []
    cur = None
    for line in s:
        m = re.match(r'\.section (\.\w+)|^(\.(?:text|data|rodata|bss|ctors|dtors))\s*$', line)
        if m:
            sec = m.group(1) or m.group(2)
            continue
        if sec != ".data":
            continue
        m = re.match(r'\.obj (\w+),', line)
        if m:
            cur = [m.group(1), []]
            continue
        if line.startswith(".endobj"):
            out.append(cur)
            cur = None
            continue
        if cur is not None and line.startswith("\t."):
            k, _, v = line.strip()[1:].partition(" ")
            cur[1].append((k, v.strip()))
    return out


def as_bytes(items):
    b = bytearray()
    for k, v in items:
        if k == "string":
            b += bytes(v.strip('"'), "latin1").decode("unicode_escape").encode("latin1") + b"\0"
        elif k == "4byte":
            if not v.startswith("0x"):
                return None
            b += int(v, 16).to_bytes(4, "big")
        elif k == "2byte":
            for x in v.split(","):
                b += int(x.strip(), 16).to_bytes(2, "big")
        elif k == "byte":
            for x in v.split(","):
                b += int(x.strip(), 16).to_bytes(1, "big")
        else:
            return None
    return bytes(b)


def cstr(bs):
    return bs.decode("latin1").replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n")


def main():
    rel, unit = sys.argv[1:3]
    over = {}
    if "--over" in sys.argv:
        for line in Path(sys.argv[sys.argv.index("--over") + 1]).read_text().splitlines():
            m = re.search(r'\b(lbl_1_data_[0-9A-F]+)\b', line)
            if m and m.group(1) not in over:
                over[m.group(1)] = line
    for name, items in objects(rel, unit):
        if name.startswith("jumptable_"):
            print(f"/* {name}: emitted by the switch in {items[0][1].split(',')[0]}; data after it goes after that function */")
            continue
        if name in over:
            print(over[name].replace("\\n", "\n"))
            continue
        if items and all(k == "4byte" and v.startswith("lbl_1_data") for k, v in items):
            if len(items) == 1:
                print(f"char *{name} = {items[0][1]};")
            else:
                print(f"char *{name}[] = {{ {', '.join(v for _, v in items)} }};")
            continue
        b = as_bytes(items)
        if b and b[0] and b"\0" in b:
            s = b[: b.index(b"\0")]
            if all(32 <= c < 127 or c == 10 for c in s) and not any(b[len(s):]):
                print(f'char {name}[] = "{cstr(s)}";')
                continue
        print(f"/* TODO {name}: {' '.join(v for _, v in items)} */")


if __name__ == "__main__":
    main()
