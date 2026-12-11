#!/usr/bin/env python3
"""Bootstrap a minigame REL for decompilation.

Usage: python3 tools/new_rel.py <RelName> ["Minigame comment"] [--dry-run]

Run `ninja` once beforehand so build/GP7E01/<RelName>/asm/auto_*.s exist (the auto split
that dtk makes for a REL with no splits). The script then:

  1. names the runtime helpers (__cvt_fp2unsigned, __div2u, ...) and ObjectSetup (the
     function _prolog calls) in config/dll/rels/<RelName>/symbols.txt;
  2. works out the translation units: every run of code between the executor
     (_prolog/_epilog) and the runtime is one C file. The file holding ObjectSetup is
     main.c, others are named by position (pre.c before the executor, sub.c after);
  3. assigns .rodata/.data/.bss to those files by which function first references each
     symbol (symbols referenced only from data follow their referrer, unreferenced ones
     follow the symbol before them), and writes splits.txt;
  4. adds a Rel() entry to configure.py (C files NonMatching, executor and runtime
     Matching) and creates stub C files under src/REL/<RelName>/.

Check the printed split plan: it warns when ownership is not monotonic, which means two
files share a section in an interleaved way and the plan needs a manual look.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

RUNTIME_AFTER_RESTOREVR = [
    ("__div2u", 0xEC), ("__div2i", 0x138), ("__mod2u", 0xE4), ("__mod2i", 0x10C),
    ("__shl2i", 0x24), ("__shr2u", 0x24), ("__shr2i", 0x28), ("__cvt_sll_dbl", 0xB0),
    ("__cvt_ull_dbl", 0x9C), ("__cvt_sll_flt", 0xB4), ("__cvt_ull_flt", 0xA0),
    ("__cvt_dbl_usll", 0xCC),
]

SYM_RE = re.compile(
    r"^(\S+) = \.(\w+):0x([0-9A-Fa-f]+); // type:(\w+)(?: size:0x([0-9A-Fa-f]+))?(.*)$")


def parse_symbols(path):
    out = []
    for line in path.read_text().splitlines():
        m = SYM_RE.match(line)
        if not m:
            out.append(None)
            continue
        name, sec, addr, typ, size, rest = m.groups()
        out.append(dict(name=name, sec=sec, addr=int(addr, 16), type=typ,
                        size=int(size, 16) if size else 0, rest=rest))
    return out


def parse_asm_refs(asm_dir):
    """Map symbol name -> list of referencing symbols (functions or data objects)."""
    refs = {}
    owner_of_line = None
    for f in sorted(asm_dir.glob("auto_*.s")):
        for line in f.read_text().splitlines():
            m = re.match(r"^\.(fn|obj|sym) (\S+),", line)
            if m:
                owner_of_line = m.group(2).rstrip(",")
                continue
            if line.startswith(".endfn") or line.startswith(".endobj"):
                owner_of_line = None
                continue
            if owner_of_line is None:
                continue
            for tgt in re.findall(r"\b((?:lbl|fn|jumptable)_1_\w+|pad_\w+)", line):
                tgt = tgt.split("@")[0]
                if tgt != owner_of_line:
                    refs.setdefault(tgt, []).append(owner_of_line)
    return refs


def prolog_callee(asm_dir):
    text = sorted(asm_dir.glob("auto_00_*_text.s"))[0].read_text()
    m = re.search(r"\.fn _prolog,.*?\.endfn _prolog", text, re.S)
    calls = re.findall(r"\bbl (\w+)", m.group(0)) if m else []
    return calls[-1] if calls else None


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    dry = "--dry-run" in sys.argv
    if not args:
        print(__doc__)
        return 2
    rel = args[0]
    comment = args[1] if len(args) > 1 else f"Minigame {rel[:4]}"
    sym_path = ROOT / f"config/dll/rels/{rel}/symbols.txt"
    split_path = ROOT / f"config/dll/rels/{rel}/splits.txt"
    asm_dir = ROOT / f"build/GP7E01/{rel}/asm"
    if not any(asm_dir.glob("auto_00_*_text.s")):
        print(f"{asm_dir} has no auto split asm; run ninja first (and keep splits.txt empty)")
        return 1
    lines = sym_path.read_text().splitlines()
    syms = parse_symbols(sym_path)
    funcs = [s for s in syms if s and s["type"] == "function"]
    funcs.sort(key=lambda s: s["addr"])

    # 1. Name runtime helpers and ObjectSetup.
    renames = {}
    byname = {f["name"]: f for f in funcs}
    save_fpr = byname["__save_fpr"]
    i = funcs.index(save_fpr)
    if funcs[i - 1]["size"] == 0x5C:
        renames[funcs[i - 1]["name"]] = "__cvt_fp2unsigned"
        rt_start = funcs[i - 1]["addr"]
    else:
        rt_start = save_fpr["addr"]
    j = funcs.index(byname["_restorevr"]) + 1
    for (name, size), f in zip(RUNTIME_AFTER_RESTOREVR, funcs[j:]):
        if f["size"] != size:
            print(f"warning: {f['name']} size {f['size']:#x} != {name} {size:#x}; stopping renames")
            break
        if f["name"] != name:
            renames[f["name"]] = name
    os_name = prolog_callee(asm_dir)
    if os_name not in byname and "ObjectSetup" in byname:
        os_name = "ObjectSetup"  # already renamed by an earlier run
    if os_name and os_name != "ObjectSetup":
        renames[os_name] = "ObjectSetup"
    text_end = max(f["addr"] + f["size"] for f in funcs)
    last_runtime = funcs[j + len(RUNTIME_AFTER_RESTOREVR) - 1]
    rt_end = last_runtime["addr"] + last_runtime["size"]
    if rt_end != text_end:
        print(f"warning: code after the runtime: {rt_end:#x}..{text_end:#x}")

    # 2. Translation units in .text.
    pro, epi = byname["_prolog"], byname["_epilog"]
    ex_start, ex_end = pro["addr"], epi["addr"] + epi["size"]
    units = []  # (file, start, end)
    if ex_start > 0:
        units.append(["pre", 0, ex_start])
    units.append(["executor", ex_start, ex_end])
    if rt_start > ex_end:
        units.append(["sub", ex_end, rt_start])
    units.append(["runtime", rt_start, text_end])
    os_addr = byname[os_name]["addr"] if os_name else None
    for u in units:
        if u[0] in ("pre", "sub") and os_addr is not None and u[1] <= os_addr < u[2]:
            u[0] = "main"
    # function name -> address, including names in the (possibly older) auto asm
    fn_addr = {f["name"]: f["addr"] for f in funcs}
    auto_text = next(asm_dir.glob("auto_00_*_text.s")).read_text()
    for a, n in re.findall(r"# \.text:0x([0-9A-F]+) \|.*\n\.fn (\w+),", auto_text):
        fn_addr.setdefault(n, int(a, 16))

    # If a data symbol is used both before and after the executor, the code around
    # _prolog/_epilog is one translation unit (m785: helpers, then _prolog/_epilog,
    # then the game). Merge pre + executor + sub into main.c in that case.
    refs = parse_asm_refs(asm_dir)
    names = {u[0] for u in units}
    if "pre" in names and ({"sub", "main"} & names) and len(units) == 4:
        def uidx(fname):
            a = fn_addr.get(fname)
            return None if a is None else next(
                (k for k, u in enumerate(units) if u[1] <= a < u[2]), None)
        shared = []
        for tgt, rs in refs.items():
            if not tgt.startswith("lbl_1_"):
                continue
            ks = {uidx(r) for r in rs} - {None}
            if 0 in ks and 2 in ks:
                shared.append(tgt)
        if shared:
            print(f"pre and sub share {len(shared)} data symbols ({', '.join(sorted(shared)[:4])}...):"
                  " one main.c that defines _prolog/_epilog itself")
            units = [["main", 0, units[2][2]], units[3]]
    c_units = [u for u in units if u[0] not in ("executor", "runtime")]

    def unit_of_func(name):
        addr = fn_addr.get(name)
        if addr is None:
            return None
        for k, u in enumerate(units):
            if u[1] <= addr < u[2]:
                return k
        return None

    # 3. Data ownership.
    data_syms = {s["name"]: s for s in syms if s and s["sec"] in ("rodata", "data", "bss")}

    def owner(name, seen=()):
        best = None
        for r in refs.get(name, []):
            k = unit_of_func(r)
            if k is None and r in data_syms and r not in seen:
                k = owner(r, seen + (name,))
            if k is not None and (best is None or k < best):
                best = k
        return best

    plan = {}
    for sec in ("rodata", "data", "bss"):
        ss = sorted((s for s in data_syms.values() if s["sec"] == sec), key=lambda s: s["addr"])
        if not ss:
            continue
        own = []
        prev = None
        for s in ss:
            k = owner(s["name"])
            if k is None:
                k = prev
            own.append(k)
            prev = k
        # leading symbols with no owner go to the first owner seen
        first = next((k for k in own if k is not None), None)
        own = [first if k is None else k for k in own]
        bounds = []
        for s, k in zip(ss, own):
            if not bounds or bounds[-1][0] != k:
                bounds.append([k, s["addr"]])
            elif False:
                pass
        ks = [b[0] for b in bounds]
        if ks != sorted(ks) or len(set(ks)) != len(ks):
            print(f"WARNING: {sec} ownership not monotonic: " +
                  ", ".join(f"{units[k][0]}@{a:#x}" for k, a in bounds))
        sec_end = max(s["addr"] + max(s["size"], 1) for s in ss)
        # sections start at 0 in the first owner's file
        bounds[0][1] = 0
        plan[sec] = (bounds, sec_end)

    # section end from the asm header (covers padding past the last symbol)
    for f in asm_dir.glob("auto_*.s"):
        m = re.search(r"# 0x0+\.\.0x([0-9A-F]+) \| size", f.read_text()[:300])
        sec = f.stem.split("_")[-1]
        if m and sec in plan:
            plan[sec] = (plan[sec][0], int(m.group(1), 16))

    # 4. Write everything.
    # Executor variant: executor_b keeps the table pointer in r0 (`addi r0, r3, _ctors@l`).
    ex_name = "REL/executor.c"
    for f in asm_dir.rglob("*.s"):
        if "_ctors@l" in (t := f.read_text()) and "addi r0, r3, _ctors@l" in t:
            ex_name = "REL/executor_b.c"
            break
    paths = {"executor": ex_name, "runtime": f"REL/{rel}/runtime.c"}
    for u in c_units:
        paths[u[0]] = f"REL/{rel}/{u[0]}.c"
    out = ["Sections:",
           "\t.text       type:code align:4",
           "\t.ctors      type:rodata align:4",
           "\t.dtors      type:rodata align:4",
           "\t.rodata     type:rodata align:32",
           "\t.data       type:data align:8",
           "\t.bss        type:bss align:8", ""]
    for k, u in enumerate(units):
        out.append(f"{paths[u[0]]}:")
        out.append(f"\t.text       start:0x{u[1]:08X} end:0x{u[2]:08X}")
        for sec in ("rodata", "data", "bss"):
            if sec not in plan:
                continue
            bounds, end = plan[sec]
            for bi, (bk, start) in enumerate(bounds):
                if bk == k:
                    stop = bounds[bi + 1][1] if bi + 1 < len(bounds) else end
                    out.append(f"\t.{sec:<10} start:0x{start:08X} end:0x{stop:08X}")
        out.append("")
    print("\n".join(out))
    print("renames:", renames)
    if dry:
        return 0
    split_path.write_text("\n".join(out))
    new_lines = []
    for line in lines:
        m = SYM_RE.match(line)
        if m and m.group(1) in renames:
            newname = renames[m.group(1)]
            line = line.replace(m.group(1), newname, 1)
            if newname != "ObjectSetup" and "scope:global" not in line:
                line += " scope:global"
        new_lines.append(line)
    sym_path.write_text("\n".join(new_lines) + "\n")
    src_dir = ROOT / f"src/REL/{rel}"
    src_dir.mkdir(parents=True, exist_ok=True)
    for u in c_units:
        p = src_dir / f"{u[0]}.c"
        if not p.exists():
            p.write_text('#include "game/object.h"\n')
    cfg = (ROOT / "configure.py").read_text()
    if f'"{rel}",' not in cfg:
        objs = []
        for u in units:
            if u[0] == "executor":
                continue  # REL/executor.c is one shared object in the "REL" lib
            elif u[0] == "runtime":
                objs.append(
                    "            Object(\n                Matching,\n"
                    f'                "REL/{rel}/runtime.c",\n'
                    '                source="Runtime.PPCEABI.H/runtime.c",\n'
                    "                mw_version=config.linker_version,\n            ),")
            else:
                objs.append(f'            Object(NonMatching, "{paths[u[0]]}"),')
        entry = (f"    Rel(\n        \"{rel}\",  # {comment}\n        objects=[\n"
                 + "\n".join(objs) + "\n        ],\n    ),\n")
        anchor = "]\n\n\n# Optional callback to adjust link order"
        assert anchor in cfg, "configure.py layout changed; add the Rel() by hand"
        cfg = cfg.replace(anchor, entry + anchor, 1)
        (ROOT / "configure.py").write_text(cfg)
    print(f"wrote {split_path}, symbols renames, configure.py entry, stubs in {src_dir}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
