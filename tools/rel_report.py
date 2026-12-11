#!/usr/bin/env python3
"""Per-function match status for one REL, from build/GP7E01/report.json (run ninja first).

Usage: python3 tools/rel_report.py <RelName> [--todo]   (--todo: only functions < 100%)
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
rel = sys.argv[1]
todo = "--todo" in sys.argv
report = json.loads((ROOT / "build/GP7E01/report.json").read_text())
total = done = 0
for unit in report["units"]:
    if not unit["name"].startswith(rel + "/"):
        continue
    pct = unit.get("measures", {}).get("fuzzy_match_percent")
    print(f"{unit['name']}: {pct if pct is not None else 'n/a'}")
    for f in unit.get("functions", []):
        p = f.get("fuzzy_match_percent")
        total += 1
        done += p == 100.0
        if todo and p == 100.0:
            continue
        addr = int(f.get("metadata", {}).get("virtual_address", 0))
        print(f"  {f['name']:<24} 0x{addr:05X} size 0x{int(f['size']):<5X} "
              f"{'missing' if p is None else f'{p:.1f}%'}")
print(f"{done}/{total} functions at 100%")
