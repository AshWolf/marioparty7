#!/usr/bin/env python3
"""Rank RELs by what is left to reach all-C: total size of functions still missing (no C).

Usage: python3 tools/allc_cost.py [Rel ...]   (default: every REL in report.json; run ninja first)
Prints missing bytes, missing count and the largest missing function per REL, cheapest first.
RELs with nothing missing are left out.
"""
import json
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
report = json.loads((ROOT / "build/GP7E01/report.json").read_text())
want = set(sys.argv[1:])
miss = defaultdict(list)
for unit in report["units"]:
    rel = unit["name"].split("/")[0]
    if want and rel not in want:
        continue
    for fn in unit.get("functions", []):
        if "fuzzy_match_percent" not in fn:
            miss[rel].append((int(fn.get("size", 0)), fn["name"], unit["name"].split("/")[-1]))
rows = sorted((sum(s for s, _, _ in v), rel, v) for rel, v in miss.items())
for total, rel, v in rows:
    big = max(v)
    print(f"{rel:12} 0x{total:05X} in {len(v):3} fns; largest {big[1]} ({big[2]}) 0x{big[0]:X}")
