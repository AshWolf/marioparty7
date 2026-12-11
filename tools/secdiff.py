#!/usr/bin/env python3
"""Compare the data sections of a compiled object with the target object.

Usage: python3 tools/secdiff.py <Rel> <file> [section ...]
  e.g. python3 tools/secdiff.py m705dll main .rodata .data .bss

Prints a unified diff of a symbol-by-symbol listing (offset, size, bytes, relocations)
for each section, so ordering and content mismatches show up directly. Symbol names are
not compared (local names differ between the target and our build); only layout and bytes.
"""
import difflib
import struct
import sys


def read_elf(path):
    data = open(path, "rb").read()
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    secs = []
    for i in range(shnum):
        name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from(
            ">IIIIIIIIII", data, shoff + i * shentsize)
        secs.append(dict(name=name, type=typ, off=off, size=size, link=link, info=info))
    strtab = secs[shstrndx]
    for s in secs:
        end = data.index(b"\0", strtab["off"] + s["name"])
        s["name"] = data[strtab["off"] + s["name"]:end].decode()
    syms = []
    for s in secs:
        if s["type"] == 2:  # SYMTAB
            stroff = secs[s["link"]]["off"]
            for j in range(s["size"] // 16):
                n, val, sz, info, other, shndx = struct.unpack_from(">IIIBBH", data, s["off"] + j * 16)
                end = data.index(b"\0", stroff + n)
                syms.append(dict(name=data[stroff + n:end].decode(), value=val, size=sz,
                                 type=info & 0xF, shndx=shndx))
    relocs = {}
    for s in secs:
        if s["type"] == 4:  # RELA
            tgt = secs[s["info"]]["name"]
            for j in range(s["size"] // 12):
                off, info, addend = struct.unpack_from(">IIi", data, s["off"] + j * 12)
                sym = syms[info >> 8]
                relocs.setdefault(tgt, {})[off] = (sym, info & 0xFF, addend)
    return data, secs, syms, relocs


def describe(sym):
    if sym["type"] == 3:  # section symbol
        return "<section>"
    if sym["shndx"] == 0:
        return sym["name"]  # extern: names are comparable
    return "<local>"


def listing(path, secname):
    data, secs, syms, relocs = read_elf(path)
    idx = next((i for i, s in enumerate(secs) if s["name"] == secname), None)
    if idx is None:
        return ["(no %s)" % secname]
    sec = secs[idx]
    objs = sorted((s for s in syms if s["shndx"] == idx and s["type"] in (0, 1) and s["name"]),
                  key=lambda s: (s["value"], -s["size"]))
    out = []
    rel = relocs.get(secname, {})
    seen = set()
    for s in objs:
        if s["value"] in seen:
            continue
        seen.add(s["value"])
        line = "%05X size %X" % (s["value"], s["size"])
        if sec["type"] != 8:  # not NOBITS
            words = []
            o = s["value"]
            while o < s["value"] + s["size"]:
                if o in rel:
                    sym, typ, add = rel[o]
                    words.append("&%s+%X" % (describe(sym), add))
                    o += 4
                else:
                    words.append(data[sec["off"] + o:sec["off"] + o + 1].hex())
                    o += 1
            line += " " + " ".join(words)
        out.append(line)
    out.append("section size %X" % sec["size"])
    return out


def main():
    rel, f = sys.argv[1], sys.argv[2]
    names = sys.argv[3:] or [".rodata", ".data", ".bss"]
    target = "build/GP7E01/%s/obj/REL/%s/%s.o" % (rel, rel, f)
    ours = "build/GP7E01/src/REL/%s/%s.o" % (rel, f)
    for n in names:
        a, b = listing(target, n), listing(ours, n)
        d = list(difflib.unified_diff(a, b, "target " + n, "compiled " + n, lineterm="", n=1))
        print("\n".join(d) if d else "%s: same" % n)


if __name__ == "__main__":
    main()
