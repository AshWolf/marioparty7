# Minigame matching playbook (MP7, GP7E01)

Read this first on every run. Keep it short: edit and prune, don't just append.

## Start here (checklist)

1. Clone the fork, `git checkout minigames` (fetch it with `git fetch --depth=20 origin minigames`).
2. Get Andrew's game files zip (Drive file `GP7E01-orig.zip`) to any path, then
   `python3 tools/setup_orig.py path/to/GP7E01-orig.zip` (unpacks into gitignored `orig/`,
   checks all 130 hashes). Never commit, push or share these files.
3. `python3 configure.py && ninja` (downloads compilers and tools; ~20 s). `build/GP7E01/ok`
   must say `130 files OK`.
4. Pick the next REL: smallest `.text` in `docs/minigame_log.md`'s queue that isn't done
   (skip m718: it doesn't exist).
5. `python3 tools/new_rel.py <Rel> "Minigame <name>"` (after a plain `ninja`, so the auto
   asm exists). Check its split plan, then `python3 configure.py && ninja`; the build must
   still say 130 OK with the new C files NonMatching (they link from asm).
6. Decompile function by function (see "Workflow"), mark files Matching, `ninja`, commit,
   push, add a row to `docs/minigame_log.md`, update this playbook.

## Workflow

- Target asm per file: `build/GP7E01/<Rel>/asm/REL/<Rel>/<file>.s`.
- Per-function status: `python3 tools/rel_report.py <Rel>` (reads build/GP7E01/report.json
  after `ninja`; NonMatching files are still compiled and scored).
- Function diff: `python3 tools/fdiff.py <Rel> <file> <function>` prints the differing
  instructions only.
- No m2c: the `m2c` package on PyPI is an unrelated project (not the decompiler); don't
  install it. Hand-decompile; MP7 REL code is `-O0`, so it is close to 1:1 with the asm.

## Build layout facts

- `REL/executor.c` (_prolog/_epilog) is one shared object in the "REL" lib of
  configure.py; each REL's splits.txt just names it. Do not list it in a Rel().
- Runtime: per-REL `REL/<Rel>/runtime.c` with `source="Runtime.PPCEABI.H/runtime.c"`,
  starts at `__cvt_fp2unsigned` (size 0x5C, right before `__save_fpr`), plus the last
  0x18 bytes of .rodata. `config.rel_strip_partial = False` is required.
- The linker warning "FORCEACTIVE symbol lbl_1_rodata_XXX ... Ignored" for the runtime's
  rodata is harmless.
- _prolog/_epilog are not always a separate file. In m785 they sit in the middle of
  main.c (helpers, then _prolog/_epilog, then the game): the code before and after them
  shares .rodata constants (0.0f, the int-to-float magic double). new_rel.py detects that
  and makes one main.c; write _prolog/_epilog into it at that position. When the code
  before the executor shares nothing, it is its own file (pre.c).
- `ninja` must print `130 files OK`; the REL step fails with "Failed to find symbol
  lbl_1_rodata_XX in any module" when a split boundary is wrong (a symbol used by two files).

## Code patterns (MP7 minigames)

- Same framework as m778: `omInitObjMan`, `MgSeq*` sequence callbacks table
  (`MGSEQ_PARAM` in .data), OMOBJ per actor with a work struct in `obj->data`.
- First .data object is often an unreferenced 0x38-byte table of
  `DATA_MAKE_NUM(charDir, 0)` (one per character), still part of main.c.
- Inlined `sqrtf` (frsqrte loop) pulls 0.5/3.0 doubles into .rodata of whichever file
  uses it first.

## Compiler quirks / matching tricks

- (fill in as learned)

## Header notes

- GW_PLAYER is padded to 0x110 at the end; `rand8` is s32 in main.h.
