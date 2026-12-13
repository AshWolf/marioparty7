#!/usr/bin/env python3
"""Rank started C minigames by what is left before the whole REL matches.

usage: python3 tools/whole_queue.py [--all]
Reads configure.py (NonMatching files) and build/GP7E01/report.json (functions below 100%).
For each REL with a NonMatching file it prints the unmatched function count, their total
and largest size, and the files. Sorted by total size left, smallest first. A file with
0 functions left still needs its .data/.bss/.rodata done. Run `ninja` first so the report
is current. C++ RELs (see the playbook) are left out unless --all.
"""
import json
import re
import sys

CPP = set("""m701 m702 m704 m708 m709 m711 m712 m713 m716 m717 m718 m720 m722 m723 m724 m725
m726 m727 m730 m731 m732 m733 m735 m737 m739 m741 m745 m747 m748 m749 m750 m751 m752 m753
m754 m756 m761 m775 m777 m779 m781 m782 m783 m784""".split())


def main():
    cfg = open("configure.py").read()
    nonm = {}
    for m in re.finditer(r'Object\(NonMatching, "REL/(m7\w+)/(\w+)\.c"', cfg):
        nonm.setdefault(m.group(1), []).append(m.group(2))
    rep = json.load(open("build/GP7E01/report.json"))
    left = {}
    for u in rep["units"]:
        parts = u["name"].split("/")
        if len(parts) != 4:
            continue
        rel, f = parts[0], parts[3]
        if f not in nonm.get(rel, []):
            continue
        fns = [int(x["size"]) for x in u.get("functions", [])
               if float(x.get("fuzzy_match_percent", 0)) < 100]
        left.setdefault(rel, []).append((f, fns))
    rows = []
    for rel, files in left.items():
        if rel[:4].lower() in CPP and "--all" not in sys.argv:
            continue
        sizes = [s for _, fns in files for s in fns]
        rows.append((sum(sizes), rel, len(sizes), max(sizes or [0]), files))
    for tot, rel, n, big, files in sorted(rows):
        desc = " ".join("%s(%d)" % (f, len(fns)) for f, fns in files)
        print("%-9s left=0x%-6X fns=%-3d largest=0x%-5X %s" % (rel, tot, n, big, desc))


if __name__ == "__main__":
    main()
