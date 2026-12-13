#!/usr/bin/env python3
"""Print a target data object as floats, s32s and text, so tables can be copied into C.

usage: datadump.py <Rel> <file> <section> <hex offset> [hex offset ...]
  e.g. datadump.py m744Dll main .rodata 310 374
Reads the target object (build/GP7E01/<Rel>/obj/REL/<Rel>/<file>.o) through secdiff.listing.
Only prints the objects asked for; never dumps a whole section.
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import secdiff  # noqa: E402


def main():
    if len(sys.argv) < 5:
        print(__doc__)
        sys.exit(1)
    rel, f, sec = sys.argv[1:4]
    want = {int(x, 16) for x in sys.argv[4:]}
    path = "build/GP7E01/%s/obj/REL/%s/%s.o" % (rel, rel, f)
    for line in secdiff.listing(path, sec):
        p = line.split()
        try:
            off = int(p[0], 16)
        except ValueError:
            continue
        if off not in want:
            continue
        b = bytes(int(x, 16) for x in p[3:] if len(x) == 2)
        n = len(b) // 4
        print("%05X size %X" % (off, len(b)))
        print("  f32:", [float("%.8g" % v) for v in struct.unpack(">%df" % n, b[: n * 4])])
        print("  s32:", list(struct.unpack(">%di" % n, b[: n * 4])))
        if all(32 <= c < 127 or c == 0 for c in b):
            print("  str:", b.split(b"\0")[0].decode())


if __name__ == "__main__":
    main()
