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
6. Before writing code, run `tools/datamap.py` and look for repeated constants: if the REL
   is several files, split it first (see "Compiler quirks"). Then decompile function by
   function (see "Workflow"), mark files Matching, `ninja`, commit
   (stage `config/dll/rels/<Rel>` too: new_rel.py writes splits and symbol names there),
   push, add a row to `docs/minigame_log.md`, update this playbook.

## Workflow

- Target asm per file: `build/GP7E01/<Rel>/asm/REL/<Rel>/<file>.s`.
- Per-function status: `python3 tools/rel_report.py <Rel>` (reads build/GP7E01/report.json
  after `ninja`; NonMatching files are still compiled and scored).
- Function diff: `python3 tools/fdiff.py <Rel> <file> <function>` prints the differing
  instructions only (it reads the last built .o: if the compile failed, it is stale).
- Target asm of one function or section: `python3 tools/fasm.py <Rel> <file> <fn|.rodata|.data|.bss> [--addr]`.
- Compact target asm for reading (folds lis/addi into `la`, shows float values):
  `python3 tools/casm.py <Rel> <file> <fn>`. Use this to write code; it is much shorter.
- Data sections, target vs ours (offsets, sizes, bytes, relocs):
  `python3 tools/secdiff.py <Rel> <file> [.rodata .data .bss]`. Use before marking a file Matching.
- Which rodata/data/bss each function uses (to find file boundaries):
  `python3 tools/datamap.py <Rel> [file]`.
- Quick check of many functions: loop fdiff and print OK/DIFF per function (fdiff ignores
  symbol names, so also run rel_report for wrong-variable references).
- Make a local `git commit` (WIP) after every few matched functions. Never splice code with a
  string that also matches a prototype (assert the anchor occurs once): one bad splice wiped
  ten matched m785 functions that had to be redone.
- Big functions (over ~0x1000 bytes): write the whole thing first, then compare with
  registers normalised (`re.sub(r'\b[rf]\d+\b','R',line)`) to fix structure before register
  numbering. Give up on register-only differences after a fair try; leave the file NonMatching.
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

- Register allocation follows declaration order. Named locals don't share registers, even
  with non-overlapping lifetimes; unused locals get none. When callee-saved registers run out,
  ternary temps and locals are spilled to the stack.
- Locals declared in a nested block get their own registers too: moving `s32 mdlId; float t;`
  into each case's loop body cut a 0x268C-byte function's diff by half.
- Value passed as an s16 argument: `extsh` each call means the local is s32; `mr` means s16.
  s16 return kept in a local: use s32 (motion ids) or you get an extra extsh.
- An initialized local array that is copied mid-function: declare it in a `{ }` block at
  that point (otherwise the copy happens at function entry).
- `x / 32.0` becomes a multiply by 0.03125 (variable first); `/ -32.0` stays a divide.
- Discarded expressions are still emitted (`frame == 0;`, `GMesStatGet(..) & 0x10;`), and
  `a == b` as a statement is `subf`. An `mr rX, r3` after a call with no use is a result
  stored in a dead local.
- Switch jump table size = highest case; add empty cases (`case MGSEQ_MODE_EXIT: break;`).
- `list[count] = j; count++;`, not `list[count++] = j`. Pass `HuMCInit(GWLanguageGet())` inline.
- Helper that is both a real function and inlined elsewhere (REL cflags have
  `-inline noauto`): write `static inline` helper + an emitted wrapper
  `void fn_1_X(args) { helper(args); }`. Spot it when a caller's asm repeats a whole small
  function with its locals in fresh callee-saved registers (pan helper, effect update, AI
  wait timers in m705). An inline that calls another inline is still expanded, but a very
  big inline body is not: copy the code into each caller instead (m705 fn_1_46E8/510C).
  If the wrapper's codegen differs (extra result register), write the emitted one directly.
- Index order: `mdlId[16 + i * 4 + j]` gives `(i*4 + j) + 16` like the target; `i * 4 + j + 16`
  doesn't.
- `x = Max * frandf()` with Max evaluated first: keep Max in a float variable first.
- Two initialized local arrays where the second copy restarts register numbering: put the
  second in its own nested `{ }` block.
- A struct local filled from an all-zero .rodata template, then every field stored: write
  `MGACTOR_PARAM param = { 0 };` and assign the fields; put `work = obj->data` in the
  declaration so its load comes before the template copy.
- `if (MgSeqModeGet() == X) { ...; return; }`: a trailing `b` to the epilogue after a call
  means an explicit `return;`.
- `lha` + `extsh` before a compare/multiply: the local is s32 (s16 local gives extsh, s32 doesn't).
- .rodata order: file-scope `static const` tables are emitted where they are defined, between
  the literal pools of the functions around them. m705's tables sit between fn_1_3D8 and
  fn_1_3DC. Function-static tables also work for codegen but land in a different place.
- A REL is often several .c files, and each file has its own literal pool. Signs of a file
  boundary: the same constant twice in .rodata (0.0f, the 0x43300000_80000000 magic, 10.0f),
  a .data/.rodata object followed by padding to an 8-byte boundary, or strings/jump tables
  that sit between defined .data objects. Map which rodata/data each function uses
  (awk over the target .s), cut files where a duplicate constant starts a new pool, and give
  each file its own .text/.rodata/.data range in splits.txt and its own Object in
  configure.py. m707 is 6 files (main, camera, stage, ball, player, group); all .bss is in
  main.c. m705's "unpooled 10.0f" and m785's leftovers are probably the same thing: re-split
  them when there is time.
- Shared types, macros, externs and prototypes for a split REL go in `include/REL/<Rel>.h`.
- math.h's `sqrtf` has static 0.5/3.0 doubles that land in .rodata of every file that
  includes math.h (most game headers do, via humath.h). If only one file's .rodata starts
  with them, the other files must skip math.h: m707Dll.h defines `_MATH_H` plus M_PI/sin/cos
  unless `M707DLL_MAIN` is defined (main.c defines it).
- Within one file, .data is emitted in source order: a function's strings and jump tables
  come right after it, so define each .data object just before the first function that
  follows it in the target (use `extern` in the header for earlier users). Zero scalars go to
  .bss; a zero aggregate (`HuVecF x = {0}`) stays in .data.
- .bss is laid out in reverse declaration order.
- `x * t / 2` gives `fmul 0.5` (`* 0.5f` written out reassociates differently).
- A double constant like 0.9000000357627869 is a folded float*double: `1.2f * 0.75`.
- Ternaries passed straight as call arguments become saved-register temps, evaluated last
  argument first. Keep them inline; don't make them locals.
- Block-scoped locals go below (lower addresses than) all function-level locals, in order of
  appearance: use nested blocks to fix stack order. Declaration order sets the rest.
- `theta += M_PI/2` and `theta = theta + M_PI/2` give different fadd operand order.
- A macro argument that is a ternary is re-evaluated at each use (one saved reg each).
- `a = b = 0` stores b first. An s16 return kept with `extsh` at store and each use: the
  local is s32.
- `frandmod(10) - 5 + tbl[i]` keeps that order; `frandmod(10) + tbl[i] - 5` reassociates.
- Unsolved: `switch` whose empty cases compile to `cmpwi` with no `beq` (m707 fn_1_45AC), and
  `add r0, r0, rX` operand order for `tbl[grp * 2 + side]` (m707 fn_1_79C).
- Bitfields are MSB first: `extrwi rD, rS, n, b` reads bits starting at 32-b-n.

## Header notes

- GW_PLAYER is padded to 0x110 at the end; `rand8` is s32 in main.h.
- MP7 differs from MP6 in gamework.h: GwPlayer 0x0C..0x0D are a byte plus bitfields
  (`unk0D_2` is read by m785), not MP6's s16 masuId; GwSystem 0x0C is bitfields
  (`unk0C_6` = 8-player mode), not storyChar.
- mic.h has `HuMCListenerCreate`/`HuMCListenerKill` (mic minigames like m785).
- MgActor uses the MP6 layout (colGroundAttr at 0x90); MgPlayer offsets match MP5/MP6
  (subMode 0x26, mode 0x28, timer 0x2C, actor 0x3C).
- score.h: `MgScoreValueIntSet`, `MgScoreUnitSet`. actman.h: `MgActorColMaskSet`.
- configure.py: `-inline noauto` is in cflags_rel only. Adding it to the game/board/zlib/
  libhu flags breaks main.dol (and so all 130 hashes).
