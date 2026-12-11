// Data directory table for Mario Party 7 (GP7E01): one DATADIR(name) line per
// files/data/<name>.bin on the disc, in plain (case-sensitive) sorted order,
// the same layout Mario Party 6 uses. main.dol's DataDirStat (0x878 bytes)
// holds 270 entries plus the terminator.
//
// Left empty on purpose: the names come from your own extracted game files.
// Generate it with:
//     python tools/gen_datadir_table.py orig/GP7E01/files/data
