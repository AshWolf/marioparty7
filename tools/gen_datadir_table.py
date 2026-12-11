#!/usr/bin/env python3
"""Write include/datadir_table.h from your extracted disc's files/data folder.

Usage: python tools/gen_datadir_table.py orig/GP7E01/files/data
"""
import os
import sys

EXPECTED = 270  # entries in main.dol's DataDirStat table (0x878 bytes / 8, minus the terminator)


def main() -> None:
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    data_dir = sys.argv[1]
    names = sorted(f[:-4] for f in os.listdir(data_dir) if f.endswith(".bin"))
    if len(names) != EXPECTED:
        print(f"warning: found {len(names)} .bin files, main.dol's table has {EXPECTED}", file=sys.stderr)
    out = os.path.join(os.path.dirname(__file__), "..", "include", "datadir_table.h")
    with open(out, "w", newline="\n") as f:
        for name in names:
            f.write(f"DATADIR({name})\n")
    print(f"wrote {len(names)} entries to include/datadir_table.h")


if __name__ == "__main__":
    main()
