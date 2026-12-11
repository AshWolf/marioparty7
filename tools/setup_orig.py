#!/usr/bin/env python3
"""Unpack the game files zip into orig/GP7E01 and check every file against config.yml.

Usage: python3 tools/setup_orig.py path/to/GP7E01-orig.zip

The zip holds orig\\GP7E01\\sys\\main.dol and orig\\GP7E01\\files\\dll\\*.rel (Windows-style
paths). The files are copyrighted: they only ever live in the gitignored orig/ folder.
"""
import hashlib
import re
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__)
        return 2
    zpath = Path(sys.argv[1])
    out = ROOT
    with zipfile.ZipFile(zpath) as z:
        for info in z.infolist():
            name = info.filename.replace("\\", "/")
            if name.endswith("/"):
                continue
            parts = Path(name).parts
            if ".." in parts or not name.startswith("orig/GP7E01/"):
                print(f"skipping unexpected entry {name!r}")
                continue
            dest = out / name
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(z.read(info))
    # Verify hashes listed in config.yml
    cfg = (ROOT / "config/GP7E01/config.yml").read_text()
    pairs = re.findall(r"object: (\S+)\n\s*hash: ([0-9a-f]{40})", cfg)
    bad = 0
    for path, sha in pairs:
        p = ROOT / path
        if not p.exists():
            print(f"MISSING {path}")
            bad += 1
            continue
        if hashlib.sha1(p.read_bytes()).hexdigest() != sha:
            print(f"BAD HASH {path}")
            bad += 1
    print(f"{len(pairs) - bad}/{len(pairs)} game files present and verified")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
