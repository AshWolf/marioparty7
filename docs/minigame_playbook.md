# Minigame matching playbook (MP7, GP7E01)

Read this first on every run. Keep it short: edit and prune, don't just append.

## Credit check (rule, before anything else)

The matching session cannot read the weekly Duet credit; the coordinator gives the figure.
Under $400: ask after every 3 minigames or 30 minutes since the last figure, whichever comes
first. From $400: ask after each minigame (about every $10 of work from $450). Use the whole
$500: Andrew (Dec 14) would rather run a little into regular usage than leave credit unused,
so don't stop with a margin; wrap up and push once a figure reaches $500. Run `date -u` before
deciding a check is due: guessing the clock asked 18 minutes early on Dec 13. No answer means wait.
Near-miss sweeping costs about $0.55 a minute (Dec 14: $465 at 01:08 UTC, $484 at 01:42), so
$10 is about 18 minutes; estimates made inside the session ran about double the real figure.

## Priority: all-C first, then byte-matching (Andrew, Dec 13 2026)

Andrew's goal is a native PC port, so what matters first is every function existing as C
that behaves like the original, with its data in C. Byte-matching comes after.

1. All-C first. For each minigame, write every function in C that compiles and does what
   the original does, and define its .data in C. Match where it comes cheap; for a large or
   stubborn function write careful non-matching C, keep the file NonMatching (the matching
   build check still passes) and move on. Don't spend long on register swaps now.
2. Order: cheapest to all-C first. `python3 tools/mg_status.py` writes
   docs/minigame_status.md (per REL: functions in C, data in C, all-C, fully matched) and
   docs/nonmatching_functions.md (every non-matching function with its fuzzy %). Add a note
   in the Notes column for anything uncertain about behaviour, to be tested in game.
   `python3 tools/whole_queue.py` still ranks what is left for full matching.
3. Byte-matching the leftovers comes after the C minigames are all-C.
4. C++ minigames stay in the queue after the C ones, with the same goal (working C/C++ for
   the port, not byte-matching). Before the first one, try a single small C++ REL to learn
   the build setup and cost, log it, and write what it takes here.
5. Credit checks follow the rule above.

## Start here (checklist)

1. Clone the fork, `git checkout minigames` (fetch it with `git fetch --depth=20 origin minigames`).
2. Get Andrew's game files zip (Drive file `GP7E01-orig.zip`) to any path, then
   `python3 tools/setup_orig.py path/to/GP7E01-orig.zip` (unpacks into gitignored `orig/`,
   checks all 130 hashes). Never commit, push or share these files.
3. `python3 configure.py && ninja` (downloads compilers and tools; ~20 s). `build/GP7E01/ok`
   must say `130 files OK`. Before every commit run `tools/check_all.sh`: it fails when ninja
   fails. Counting OK lines alone passed on a stale .rel after a failed REL link, and m740
   was pushed broken that way (fixed the next run).
4. Shared helpers repeat across RELs: before decompiling one, grep this repo's matched
   RELs (`src/REL/*/main.c`) for its strings or odd constants. The debug camera
   (`"RotX (L-stk)"`), SE pan (`Hu3D3Dto2D`, 576/48/80) and voice pan/volume loops of m743
   came from m715 with only constants and field names changed. m788's fn_1_98FC is a
   different debug camera (`"VECX:%f"`..`"ATAN:%f"`, pad stick moves pos/target).
   Whole library files repeat too: m744's spline.c is m715 fn_1_6030..6BBC reordered, and
   its collision/camera/pool/task-list files (no strings) were each one small file each
   with its own .rodata pool: split them first, they match fast; main/player can wait.
5. Before decompiling a new REL, run `python3 tools/twinfind.py <Rel>` (seconds): it lists
   every function that already exists, exactly or at 90%+, in a Matching file of another
   REL, with the file to copy from. m765 found 35 of 104 (m764/m768 main and hit, m767
   camera), which also shows where its files start. Port with libmatch/libport. twinfind
   misses near-twins that differ in size: also read the same developer's whole file for the
   same job (m766 chara's 110A4/1164C are m767 chara's CFD8/D5E4 with new cases; they
   matched on the first or second build). After copying another REL's header, delete its
   fn_1_ prototypes and run `python3 tools/addprotos.py <Rel> <file>` per written file.
6. Pick the next REL: `python3 tools/rel_queue.py` lists the unstarted m7xx RELs by .text
   size; take the first (m718 has no REL).
7. `python3 tools/new_rel.py <Rel> "Minigame <name>"` (after a plain `ninja`, so the auto
   asm exists). Check its split plan, then `python3 configure.py && ninja`; the build must
   still say 130 OK with the new C files NonMatching (they link from asm).
8. Before writing code, run `tools/datamap.py` and look for repeated constants: if the REL
   is several files, split it first (see "Compiler quirks"). Run `secdiff .rodata` on the
   NonMatching build too: a repeated 0.0f/1.0f/35.0f near the end of the range, or a
   float padded to 8 bytes before more floats, marks a second file (m740 at 0x434, m743
   cpu.c at 0x9A0C, m788 fb.c at 0x210: all found late). Then decompile function by
   function (see "Workflow"), mark files Matching, `ninja`, commit
   (stage `config/dll/rels/<Rel>` too: new_rel.py writes splits and symbol names there),
   push, add a row to `docs/minigame_log.md`, update this playbook.

## Workflow

- Never run permute.py in the background on a file you are also editing or building: it
  rewrites the .c file and its ninja runs race yours (lost edits, missing transform_dep files).

- Target asm per file: `build/GP7E01/<Rel>/asm/REL/<Rel>/<file>.s`.
- Per-function status: `python3 tools/rel_report.py <Rel>` (reads build/GP7E01/report.json
  after `ninja`; NonMatching files are still compiled and scored).
- Function diff: `python3 tools/fdiff.py <Rel> <file> <function>` prints the differing
  instructions only (it reads the last built .o: if the compile failed, it is stale).
- Target asm of one function or section: `python3 tools/fasm.py <Rel> <file> <fn|.rodata|.data|.bss> [--addr]`.
- Compact target asm for reading (folds lis/addi into `la`, shows float values):
  `python3 tools/casm.py <Rel> <file> <fn>`. Use this to write code; it is much shorter.
  Switch cases reached only through a `.4byte fn+0x..` jump table get `.J_<addr>:` labels.
  If that table sits in the neighbouring file's .data range, the split is wrong: move the
  table's range to the file that owns the function (m766 h.c).
- Float values of a file's rodata objects (vectors too): `python3 tools/rodata_vals.py <Rel> <file> [addr...]`.
- Data sections, target vs ours (offsets, sizes, bytes, relocs):
  `python3 tools/secdiff.py <Rel> <file> [.rodata .data .bss]`. Use before marking a file Matching.
- Which rodata/data/bss each function uses (to find file boundaries):
  `python3 tools/datamap.py <Rel> [file]`.
- Whole .data as C, in target order: `python3 tools/datagen.py <Rel> <file> [--over f.c]`.
  It writes strings and pointer tables itself; give tables of numbers in the --over file
  (one line per object, `\n` inside a line adds unreferenced padding objects after it).
  m714's 112 .data objects came out matching on the first build with all data named.
- Quick check of many functions: `python3 tools/fchk.py <Rel> <file> [fn ...]` rebuilds
  the .o, then prints OK/DIFF per function (fdiff alone does NOT rebuild: run ninja first).
  Since m758, fdiff compares branch distances (`.L+N`) and bss/function names, so a branch to
  the wrong place (an `if` closed too late) or a swapped `a = b = 0` shows as a diff. `-n`
  hides names again for files that name bss differently from the target.
- Put functions in target address order with `python3 tools/forder.py <Rel> <file>`
  (`--check` only reports). Write code in any order, then run it once before the data step.
  forder stops on data between functions; `python3 tools/reorder.py <file.c>` instead keeps
  each data block glued to the function after it (place data before its first user first).
- Sibling port flow (m771 from m770): libmatch/callmap give a sibling-to-target name map
  (map.json with "funcs" and "data"); `python3 tools/portfns.py sib.c map.json fn...` prints
  renamed bodies; then fix changed constants, struct offsets (offmap) and add protos.
- Function-local `static const` tables are emitted with their function, after earlier
  functions' tables but before their floats; if the target interleaves tables of two
  functions, make them file-scope `static const` in target order before the first user (m771 d).
- A string literal or a pad shown as a size diff only (0x12 vs 0x14) in secdiff is harmless;
  check_all is the judge.
- Data initializers from target bytes: `python3 tools/cinit.py` prints rodata/data as C
  (`.4byte`, `.2byte` as s16, `.byte` as hex). MGSEQ_PARAM hooks written as `void f(void)`
  need `(MGSEQ_FUNC)` casts in the initializer.
- Twin per-team functions (same code with index 0 and 1): write one Python template with the
  index as a parameter and generate both (m755 7AA8 matched on the second build). Read both
  asm listings first; the team-0 twin often has extra branches, so patch its output.
- Big files: one fragment per function group (fn/<addr>.c, sorted) plus a head.c, joined
  into the .c (and include/REL/<Rel>.h for a split REL) by a small build.sh; padded structs
  from a spec file by `python3 tools/structgen.py spec.txt` (format in its header; m788's
  spec is the example in the m788dll.h structs). Rebuild one fragment at a time with fchk.
- Make a local `git commit` (WIP) after every few matched functions. Never splice code with a
  string that also matches a prototype (assert the anchor occurs once): one bad splice wiped
  ten matched m785 functions that had to be redone.
- Write the whole file first, then fix structure with `tools/fdiff.py ... -r` (register
  numbers ignored) before register numbering.
- Register or stack-slot swaps: `python3 tools/permute.py <Rel> <file> <line> <count> <fn>`
  tries every order of `<count>` consecutive declaration lines and keeps the best (m757:
  fixed 4 functions in minutes). It rebuilds only the one .o, so 720 orders take minutes.
- Fast loop: `ninja build/GP7E01/src/REL/<Rel>/<file>.o` (0.14 s) then fchk/fdiff; run the
  full `ninja` only before a commit. Order isn't always the answer: a pointer/counter swap in
  fn_1_3090 needed `*p = x; p++; n++;` instead of `*p++ = x; n++;`.
- No m2c: the `m2c` package on PyPI is an unrelated project (not the decompiler); don't
  install it. Hand-decompile; most MP7 REL code is `-O0` and close to 1:1 with the asm
  (see "Optimized files" for the rest).

- Big multi-file REL: split first, match and push the small files, and leave a large AI or
  effect file (m764 cpu.c 0x3D38, effect.c 0x2798) NonMatching unless credit is plentiful.
  Partial progress in a NonMatching file earns nothing in the report.
- Before starting, check that the REL splits: m790 is one 0xE86C file (one shared .rodata
  pool, no repeated 0.0f) and was left set up but NonMatching. RELs whose auto rodata has
  several `.float 0` lines (m773, m738, m770, m765) split into small files: take those first.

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

- **Shared 7-file template (m738, m773, maybe more):** main / b (camera, model and
  motion loaders, SE; ~72 fns) / player / stageobj / effect / score+timer /
  colman. m738 g.c = m773 colman.c and m738 d.c = m773 stageobj.c with small edits
  (table sizes, mtnId count, extra branches). Before writing a file, compare its
  function sizes with the twin's (`casm.py | wc -l` per fn) and start from the twin.
  The work struct starts with a PLAYER (col 0xF0 incl. 0x18 tail, pos 0x104,
  vel 0x110, rot 0x11C); later player fields shift between games.
- **mdlId/motId locals are s32** even though read with lha: an s32 local passed to an
  s16 (HU3D_MODELID) param gives `extsh` at each call; an s16 local gives `mr`.
- **All .bss lives in main.c** (reverse address order); other files declare typed
  externs locally. Use pad words where the target symbol is bigger (e.g. `C8` 8 bytes
  = pointer + `s32 lbl_1_bss_CC`).
- Unreferenced .data after a jump table: define it after the last function.
- A function-local `static const` 0x60 struct copied with `*(T *)col = tmpl;` gives
  the lwzu/stwu copy loop straight into the destination (m738 B114 wall setup).
- When a function is near the 14-FPR limit, inline temporaries (fabs, fmodf) spill
  through the stack; if your build spills differently, look for a variable the
  target reuses (one float var for several roles) rather than a new one.
- An empty sequence hook that still calls the check: `if (fn() != 0) { return; }`
  gives `cmpwi; bne` (an empty `if (fn() == 0) {}` gives cntlzw instead).

- **Shared camera/light/sound library ("b.c")**: m738's 0x1108-0x6C14 (72 functions:
  light, fog, camera views and fit, shadow, model/motion cache, SE pan/volume, angle and
  segment-distance helpers) appears in m742, m770, m706, m769, m771, m772, m773, m774. Spot
  it by function-size signature in the auto asm (first sizes 48,1,1,66,22,25,45,10,26,26
  instructions). m773 has 73 (two extra small ones). Port src/REL/m738Dll/b.c rather than
  rewriting: `python3 tools/libmatch.py m773Dll b <Rel> main --map m.json` finds it and
  maps functions and data; `python3 tools/libport.py src/REL/m773Dll/b.c m.json out.c
  [--extern-bss]` renames everything (m770: 73/73 on the first build). Types are in
  include/REL/camlib.h. The `tan` in the shadow setup is an inline `tanf` wrapper.
  One command now does all of it: `python3 tools/libsetup.py <Rel> "Minigame mXXX"` (new_rel,
  find library, split main/b/c, port, fchk; m774 and m771 were 73/73 with no edits).
  Its "not in map" list names m773 functions this REL lacks or changed: delete the missing
  ones from the port, rewrite the changed one (compare casm of both, normalised), and always
  run secdiff afterwards, because fchk ignores relocation targets and a constant can differ
  (m742: shadow fov 10.0f, not 20.0f; it also drops m773's fn_1_278C and the four
  segment-distance helpers, and its camera-fit function has no aspect correction block).
  By hand: `tools/new_rel.py`, then `python3 tools/mksplit.py <Rel> main=A0
  b=<start> c=<start> ...` (text starts; rodata/data follow from datamap, all .bss stays
  in main) and `python3 tools/apply_split.py <Rel>`. A function libport reports as "not in
  map" is a REL-specific variant: diff it against casm by hand (m769's camera update just
  drops three trailing set calls). The .data GXColor shows as size 1+3 in secdiff; harmless.

## C++ RELs (written as C, started on m712, Dec 14 2026)

- RELs whose .data has "Sequence Manager Example ObjectSetup" are C++: `new` through a
  small allocator function, delete-style `if (p) dtor(p, 1)`, pointer-to-member tables
  `{0, -1, fn}` in .data, and one `__sinit` per file listed in .ctors.
  Others: m704, m713, m717, m723, m724, m733, m747, m750, m754.
- Write them in C so the fn_1_ names stay and objdiff counts them (see include/REL/m712dll.h):
  explicit `this` first argument; vtables as `{rtti, rtti, {fn...}}` data; `new T(a)` is
  `p = fn_1_390C(sizeof(T)); if (p) p = ctor(p, a);`; `delete p` is `dtor(p, 1)`; derived
  ctors and dtors inline the base body (set base vtable, build, then set own vtable).
  Struct-by-value args and returns (HuVecF) compile the same as C++ (caller copies, passes a
  pointer; return through r3).
- The OMOBJ field the C++ base uses for its back pointer is at 0x4C, which is `work[0]` in
  our OMOBJ, not `data` (0x5C).
- `if (p)` gives `cmplwi`; `if (p != NULL)` gives `li r0,0; cmplw`. Use the bare form.
- All of the REL's .data and .bss sit in main.c's split, so main.c defines every class's
  data (vtables, member-function tables, bss) and the subs use them extern.
- A file's static initializer goes in .ctors with
  `__declspec(section ".ctors") static void (*const name)(void) = fn;` (compiles fine).
- m712 sub5 is the MSL __ptmf helpers: kept as asm functions, Matching.
- Type a member function's `this` as the class pointer, never `void *` plus a cast local:
  the local spills `this` to the stack (`stw r3,8(r1); lwz r31,8(r1)`) and shifts every slot.
- Copying a `{0, -1, fn}` table entry into a member goes through a stack temp:
  `M712_PTMF state; state = lbl_1_data_X; this->state = state;`. A call through one is
  `if (fn_1_9478(&p)) ((void (*)(T *))p.func)((u8 *)this + p.thisOfs);`; the target calls
  __ptmf_scall (fn_1_954C) instead, so those functions stay NonMatching (logic the same).
- Stack order with inner blocks: a temp declared in a later `{ }` block gets a lower slot than
  an array in an earlier block, so `{ float posX[4] = ...; }` ... `{ M712_PTMF state; ... }`
  reproduces "array high, temp low" when one top-level declaration order cannot.
  Inline-call temps go below all block locals, so a PTMF copy that sits below a late-initialised
  `{ HuVecF v = {0,0,0}; ... }` block is a `static inline void Set(T *this, s32 no, M712_PTMF f)`
  call (m712 8314).
- A call that computes the pointer argument before an earlier float argument means the
  parameter order is the other way round (args are evaluated right to left): m712 fn_1_2058 is
  `(float pos, float *speed)`; the ABI registers are the same, so only the call order moves.
- An unused `addi rN,r1,X` held in a saved register is a pointer local (`p = &tmp; up = *p;`).
- A big init function whose table copies (`lwz/stw` from rodata) sit right before each loop,
  with `this->base.obj` reloaded every time and a new counter register per loop: put each table in
  its own `{ }` block before its loop, drop the cached obj local, and give each loop its own
  counter (`mdlNo = i + 6` style index locals too). m712 7F4 went from 66% to 98.6% this way.
  `-lang=c` rejects non-constant aggregate initialisers: write `= {0}` then assign elements.
- Twelve saved float registers in a small vector function (params loaded b-then-a per component,
  `fadds fA; fmr fB,fA; stfs fB`) is one `static inline float f(float a, float b, ...)` called per
  component: m712 sub1's four lerp/bezier helpers all matched this way.
- `cmpwi r3,N; beq +8; b ...` for a single test of a call result is a one-case `switch`.
  A 2D float table indexed `slwi r0,rX,1; slwi r4,r0,2` (and `+1`) is flat `[r * 2]`/`[r * 2 + 1]`
  (m712 16D8).
- `lfs/stfs` per component out of a call's return slot is `tmp = f(); v.x = tmp.x; ...`; a jump
  table one entry longer than your switch is an explicit empty `case N: break;` (m712 1214).
- If an inline's local gets its register after a later inline call's, wrap the body in a second
  inline (`Done(p) { DoneBody(p); }`): nested inline locals are allocated after the outer ones
  (m712 6FF0).
- Inline stack slots are handed out breadth first: a function's own inline calls in order, then
  the calls nested inside them. When a nested inline's locals sit above a sibling's in the
  target, move that call up a level (m712 5008: the sway tail's `fn_1_47F4()` belongs in the
  caller's switch, not inside the sway inline). A big function whose locals sit far above
  where yours do usually has its case bodies written as inline calls.
- A saved register set to `addi rN,r1,X` (X an inlined parameter's copy) and never read is an
  unused pointer local declared first in the inline: `T *p = &param; (void)p;` (m712 4BD0; a
  plain unused local goes to the stack instead).
- A field store with `extsh` before `sth` of an s16 parameter is an explicit `(s16)` cast.
- MWCC hands out saved registers in this order: function-level locals, then the parameters and
  locals of inlined calls (in source order), then locals of inner `{ }` blocks. A local that sits
  below the inline temps in the target belongs in a block (m712 6BCC: `case 0: { s32 frame = ...`).
  A field write through a register the target loads first (`lwz rX; li r0,1; stb r0,..(rX)`) is
  an inline setter taking the object pointer.
- `lha rA,X(rB); mr rC,rA; extsh r0,rC` right after a pointer load is an inlined getter
  (`return p->hp;`) called with that pointer (m712 actor hp, fixed four functions). A value
  computed and thrown away (`subf; subf; or; srwi 31`) is `if (a != b || TRUE)`.
- m712 sub1 leftovers fixed by: `fmr f26,f27; fmr f28,f26` after an inline sqrt means a small
  inline helper returning `sqrtf(x*x+z*z)`; `/ 2.0f` (not `* 0.5f`) when the constant loads last;
  an int parameter saved before the float ones is declared before them; z converted before x
  with x in the higher float register is `fx; fz;` declared, then `fz = *z; fx = *x;`.
- MWCC inlines an `inline` function at calls after its definition, but a call placed before the
  definition (with a plain prototype in the header) stays out of line and emits it (weak). m712
  fn_1_6630 works that way: `inline` definition, called by the earlier fn_1_6370, inlined later.
  The inlined body also keeps `if (a != b || forceF)` as cmplw/bne, which a macro with a literal
  TRUE never does. Where the target emits a helper with no earlier caller, keep the real function
  and use a `static inline` copy of its body at the inlined sites (closer registers than a macro).
- m754 (second C++ REL, Dec 20): m712's sub1 camera library ported by libport and renamed;
  sub5 (__ptmf asm) copied from m712. A C++ virtual call through r3 (`lwz r12,4(r3)`) can't be
  written in C either, so those callers stay NonMatching like the __ptmf_scall ones.
- In -lang=c a declaration after a statement is a syntax error; to give an array a lower slot,
  open a nested `{ }` block for it.
- `addi r3,r3,OFS; addi r0,r3,4` / `+8` when storing a vector's y and z (x folded into one addi)
  is the field indexed as an array: `((float *)&dst)[1] = src.y` (m754 sub4 M754_VecStore macro;
  fixed five functions at once).
- An empty C++ member dtor `if (&member)` check (`addi; cmplwi; beq +4`) comes from an inline
  dtor called with del 0 (`M754_ColDtor(&tile->col, 0)`); a literal `if (&x->m) {}` is dropped.
- Getter levels: count the `sth/lha` round trips before a value lands in its register. Each
  inline local and each inline return adds one once registers run out; pick a getter with or
  without a local to match, and type the caller's variable s32 when the target `extsh`es it on
  every use (m754 AE60).
- The register numbers in a big function follow declaration order (r31 down): when the target
  uses a different counter for a first small loop, it is a separate variable declared after the
  main ones (m754 BD18 matched by adding `p` after `i, j, camBit, mask`).
- `/ 2.0f` vs `* 0.5f`, `cell = prevCell = 3` (stores prevCell first), and `ret = f(); Copy(&dst,
  &ret)` through a pointer inline all came up again in m754.
- Not every REL with the "Sequence Manager Example ObjectSetup" string is C++: m733 has no
  `new`, vtables or PTMFs and is a plain C file of globals. Check for `{0, -1, fn}` data and an
  allocator call before setting up the C++ scaffolding.
- Also C++ (strings "vector length error", "new.cpp"), sharing about 550 library
  functions: m701, m702, m782, m784.

## Compiler quirks / matching tricks

- `==`/`!=` float compares come out with the operands swapped: `x != 0.0f` loads the
  constant into f1 first, `0.0f != x` loads x first. Write the opposite order to what the asm
  shows (m733: fixed several functions). `<`, `>`, `<=`, `>=` keep source order.
- A double constant that is two floats added in double precision (m733 0.6750000268220901 =
  0.6f + 0.075f) is written `((double)0.6f + (double)0.075f)`; `0.6f + 0.075f` folds to float.
- Functions that are one body with constant array indices (m733 8F18/9974/A3B8, runner 0/1/2)
  come from a macro or copy-paste; write the body once as a template and expand it with a
  throwaway script so each copy keeps constant offsets (an inline with an index param does not).

- m774 lessons (Dec 13): (1) the filtered-asm F pattern hides `lwz r0/r1x, X(r1)`, so a
  call arg or loop bound that seems to come from an "uninitialized" r0/r18 is really a stack
  slot (inline params and inline return values live there). Read casm unfiltered before
  calling it a compiler bug. (2) Argument load order follows the prototype's declaration
  order, not the register: `F1C4(pos, float, float, float, u8)` and `(pos, u8, float...)`
  use the same registers but load r4 after or before the floats. Declare the order the
  target loads. (3) secdiff `cut -c1-80` hides diffs inside long entries; cmp the REL when
  check_all fails (main.c CAMFIT fov 45/320 found that way). (4) An unreferenced file-scope
  static const struct is still emitted and explains a rodata gap. (5) Pass a file-scope
  static const GXColor by value, not a local copy. (6) twinfind "exact" ignores immediates:
  recheck loop counts (m769 used 5 screen test points, m774 8).

- Sibling RELs from the same developer share whole files: m768 camera.c is m764 camera.c with
  new constants (debug camera with "PX:%f" prints, shake, lerp). Before writing a file, look for
  a matched REL with the same function sizes, strings or call pattern and copy it.
  m767 is m768's twin: camera, model, effect, event and chara copied over with new ids, work
  offsets and SE numbers matched in one session. When a copied function has extra r3/r4 temps
  where yours uses r0, look for a missing branch (m767 effect fn_1_AEBC had a third `else`).
- `x = (HuVecF){...}` (m765 g.c 9E78: a pointer register appears where no named
  local can explain it; a `tmp` + pointer local gets the register order wrong) copies through a register (`addi rN, r1, off`); once r14-r31 are used up the
  same code stores that pointer to the stack and reloads it. It is still a plain compound
  literal. A literal with a variable element (`{ g.x, 0.0f, -150.0f }`) copies the const
  template first, then stores the variable over it.
- Float compare operand order: `if (f)` and `if (!f)` load the variable first; `f != 0.0f`
  and `f == 0.0f` load the literal first (m768 effect.c).
  The same goes for `a * 0.5f` (literal loaded first) and `a / 2.0f`, which the compiler
  turns into a multiply by 0.5 with the variable loaded first (m766 c.c fn_1_3F54). Also for
  an int: `time / 4.0f` loads time first, `time * 0.25f` the constant (m766 f.c 9374).
  `p->x = p->x + 10.0f` loads the constant first; `p->x += 10.0f` loads x first.
- An extra FPR temp for a libm result (`frsp f25` after acos) is a float local:
  `ac = acos(dot); angle = 180.0 * (ac / M_PI);` (m766 f.c 9E78).
- Float register swaps between two locals: `python3 tools/declperm.py <Rel> <file> <fn>
  '<json orders>'` rebuilds once per declaration order and prints fchk for each (m766 c.c:
  moving `t` up to just after `dist` fixed three functions).
- A `switch (frand() % 3)` whose value sits in a saved register needs a local:
  `rnd = frand() % 3; switch (rnd)`.
- Particle helper template (16 per-camera particle models, 150 slots, 0x38-byte work entry per
  slot, hook fades color/scale): m768 effect.c. fn_1_D0D8 (m767 fn_1_B888) has an r27/r28 swap
  of param and `i` that declaration order, param order and a partial permute didn't fix.
- Register allocation mostly follows declaration order, but use counts matter too: in
  m746 fn_1_40F8 a pointer param moved to the right register only after
  `*p = x; p++;` (more uses) replaced `*p++ = x`. Named locals don't share registers, even
  with non-overlapping lifetimes; unused locals get none. When callee-saved registers run out,
  ternary temps and locals are spilled to the stack.
- Three floats that the target keeps on the stack at 4-byte steps (not in f2x registers)
  are one `HuVecF` with x/y/z used as separate values (m746 fn_1_1FB4).
- Two local arrays (or HuVecFs) in the wrong stack order: swap their declarations (later
  declared gets the lower address at -O0 too, m746 fn_1_AE8/6124, m788).
- A non-static `inline` function defined before its caller is expanded there with
  constants propagated, and is still emitted at its own address when an earlier function
  calls it through a header prototype (m746 fn_1_3A28).
- Volatile-only register differences (fdiff -r says "instructions match") spread across a
  big -O0 function: two sessions of rewrites never fixed one (m785 fn_1_156C, m746
  fn_1_1FB4). Stop there, leave the file NonMatching and move on.
- Locals declared in a nested block get their own registers too: moving `s32 mdlId; float t;`
  into each case's loop body cut a 0x268C-byte function's diff by half.
- Value passed as an s16 argument: `extsh` each call means the local is s32; `mr` means s16.
  s16 return kept in a local: use s32 (motion ids) or you get an extra extsh.
- An initialized local array that is copied mid-function: declare it in a `{ }` block at
  that point (otherwise the copy happens at function entry). Its data still sits at the
  start of the function's literal pool.
- A struct local stored field by field with `li` per field (not a template copy): assign
  each field in the stored order (m757 MGACTOR_PARAM: 10, 14, 1C, 18, 20, 24).
- `HuSin(t * 0.5f)` loads 0.5 before converting t; `HuSin(t / 2.0f)` converts first.
  `HuSin((float)t)` gives fsubs for an int t (no cast gives fsub).
- An inlined helper can need a different declaration order than its emitted wrapper (stack
  slots of the inlined copy). If so, write the wrapper as its own full function.
- A ternary passed to a call shows as `li rA; mr rB, rA` when it went through a local:
  `x = c ? a : b; f(x);` with a dedicated local. `return c ? 0 : v` vs `if (c) return 0;`
  changes whether the result goes through a saved register.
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
- Many helpers both emitted and inlined into later callers (m715: about 20): use
  `Object(..., extra_cflags=["-inline auto"])` for that file and drop the `inline` keywords;
  every function is emitted and auto-inlined below its definition. A big helper (m715
  fn_1_226C) is not auto-inlined: add a `static inline` copy for its caller. Non-static
  `inline` with `-inline noauto` does not emit uncalled helpers.
- Struct offsets look shifted by a constant: check struct sizes with a compile-time check
  like `static char chk[sizeof(T) == 0x24 ? 1 : -1];` in a scratch fragment.
- A float local saved in its own register and copied with `fmr` right after `frsp`
  (`frsp f25,f1; fmr f30,f25`): the call result went through an extra local first
  (`a = atan2(..); angle = a;`, m715 fn_1_4FFC).
- Locals initialized after a division in the asm (`li r26,0x68` after `fdivs`): assign them
  there, not at the declaration (m715 fn_1_7530).
- Unsolved (m715 fn_1_164/6D8): `camPos = fn(t, &a, &b)` where the target returns the
  struct into a compiler temp at the bottom of the frame and copies it, while ours passes
  &camPos directly. Block init, `*&x =`, and an inline wrapper didn't reproduce it.
- Index order: `mdlId[16 + i * 4 + j]` gives `(i*4 + j) + 16` like the target; `i * 4 + j + 16`
  doesn't.
- `x = Max * frandf()` with Max evaluated first: keep Max in a float variable first.
- Two initialized local arrays where the second copy restarts register numbering: put the
  second in its own nested `{ }` block.
- A cos() result held in a saved FPR is a compiler temp from one inline expression
  (`mag * sin(a) / cos(a)`, cos evaluated first), not a local (m762 fn_1_1B1C).
- Viewport/scissor floats kept on the stack, not in FPRs: they were float arrays
  (`float vpXW[2], vpYH[2]`).
- A param passed through `clrlwi 16` is u16 (MgPlayerCreate camBit). `extsh` means s16.
- A local initialized before a local array's template copy: declare it with its initializer
  before the array (`s32 count = 0;` above `HuVecF tbl[3] = {...}`, m762 fn_1_51F8).
- An "uninitialized local" theory is usually wrong: `fdiff -s` (ignore stack offsets) showed
  the target just reloaded `player->actor`. int-to-float inside sin() needs `(float)x` for fsubs.
- File-scope `static const` objects (GXColor, float[3]) placed before the first function land
  right after the math.h doubles at the top of .rodata.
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
  main.c. Tables that sit in main.c's .rodata range but are used only by a later file are
  non-static `const` in main.c with `extern const` in the other file (m740 rodata_50-3B4).
  Existing splits can still hide a boundary: run secdiff .rodata after the first build and
  split again when it shows a repeated constant (m768 object.c held a separate com.c).
- At -O0 a missing call to an existing helper means the target inlined it by hand: write the
  loop inline with its own locals. Locals that land on the stack instead of in registers, or
  a call evaluated before a factor, are fixed by declaration order and by moving the factor
  into a local first (m768 fn_1_9FA0 923 to 0 diff lines).
  m705's "unpooled 10.0f" and m785's leftovers are probably the same thing: re-split
  them when there is time.
- Shared types, macros, externs and prototypes for a split REL go in `include/REL/<Rel>.h`.
- A later file whose asm uses literals from main.c's pool (m740 game.s used main's 40f, 23f,
  360f, 0.5f, link error "Failed to find symbol lbl_1_rodata_XXX"): give those values names
  in main.c as one-element arrays, `const float lbl_1_rodata_3FC[1] = { 40.0f };`, used as
  `[0]` (a scalar `const float` is folded back into a literal). Define them where the pool
  entry sits; for one that must follow the user's pool, declare `extern` before and define
  it after with `__declspec(section ".rodata")` (otherwise the extern-first object lands in .data).
- secdiff `.bss` too: target symbol sizes include unreferenced tail space (m740 bss_30 0x14,
  bss_44 0x10, bss_1A5C 0x1C); add dummy arrays at those spots in the reverse-order list.
- math.h's `sqrtf` has static 0.5/3.0 doubles that land at the top of .rodata of every file
  that includes math.h (via humath.h), used or not; inlined calls use separate 0.5/3.0
  literals in the caller's pool. A file without the statics must skip math.h: define
  `_MATH_H`, M_PI, sin/cos/atan2 before the includes (m707Dll.h; m757 game.c). If it calls
  sqrtf, add a local `static inline` copy with plain `.5`/`3.0` literals (m757 game.c).
- An unlisted 4-byte zero in secdiff before an 8-aligned double is just alignment padding;
  the build hash is the real check.
- Within one file, .data is emitted in source order: a function's strings and jump tables
  come right after it, so define each .data object just before the first function that
  follows it in the target (use `extern` in the header for earlier users). Zero scalars go to
  .bss; a zero aggregate (`HuVecF x = {0}`) stays in .data.
- .bss is laid out in reverse declaration order. When the target's .bss starts with a
  4-byte pad (`pad_05_00000000_bss`), declare a dummy `lbl_1_bss_0` last (m755).
- `call1() == call2()` runs call2 first (m755: `Hu3DMotionMotionMaxTimeGet(m) ==
  Hu3DMotionTimeGet(m)` gives the TimeGet call first). Call arguments that hold calls are
  also evaluated right to left (a PosSet with two `sin` args computes the y arg first).
- An initialized local array (`s32 idx[7] = {1, ...}`, `char *names[2] = {"a", "b"}`) shows
  as lwz/stw copies from a rodata object at the top of the function; its strings land in
  .data in declaration order.
- Two inlines' stack slots in the wrong order: wrapping one of them in one more inline (a void wrapper that just calls it) moved its slot below the other's (m776 ObjectSetup). A wrapper that returns a value adds a temp, so it made m744 fn_1_43CC worse.
- Two inlined copies of one helper with their stack slots swapped: give the later caller its own copy of the inline with the locals declared in the other order (m742 fn_1_C9C0).
- `cmpwi rX, N; b END` with no beq in a switch dispatch is an empty case N-1 (`case 3: break;` gives `cmpwi 4`; `case 0: case 1: break;` gives `cmpwi 2`). Find the value from the state machine, not from the compare (m786 CA08/317C, m768 7958).
- A file whose functions all match can still fail the REL check when marked Matching; that means its data differs, so leave it NonMatching and note it (m742 d.c).
- A table compared with `cmpw` against a u16 pad value is `s32`, not `u32` (u32 gives cmplw).
- `x * t / 2` gives `fmul 0.5` (`* 0.5f` written out reassociates differently). For
  `fmuls x, 0.5` with x first, write `x / 2.0f`; `x * 0.5f` loads the constant first.
  Same for 0.125: `dir.x / 8.0f` loads dir.x first (m736 fn_1_40E0), and `x / 2` with an
  int literal (m740), and `x / 4.0f` for 0.25 (m768). `(a - b) / 2.0f` loads a, b, then 0.5 (m719).
- `x *= c` loads x before c; `x = x * c` loads c first. It can also swap GPRs elsewhere: the
  allocator seems to rank by use count, not declaration order (m719 fn_1_55F0).
- `fabs fA, fX; fmr fB, fA` feeding a compare: pass the expression straight in,
  `if (fabs(a - b) > lim)`, with no dx/dist locals (m719 1828, 68F8). Same for a field or a
  call: `fabs(player->rot.y)` (m786 594), `fabs(fn_1_6584(a, b))` (m742 8BBC/958C). A float
  local or a float-returning inline in between gives frsp instead of fmr.
- A float compare with a plain `bge skip` (no cror) is `if (e < lim) { ...; break; }`, not
  `if (e >= lim) continue;` (m719 fn_1_1828).
- `MAKE_MESSID` is not defined in MP7 headers (it compiles as an implicit call): write the
  literal (`0x2B0000`). `x &= ~PAD_BUTTON_A` gives `rlwinm 24,22`.
- An unused trailing param still matches (`fn(player, s32 (*tbl)[4])`): add it when callers
  load an extra argument register (m719 fn_1_55F0).
- By-value struct params (HuVecF) are passed as pointers to caller-made copies (copied
  right to left into stack temps). Write the callee with `HuVecF pos` params; no inline
  wrapper needed (m734 fn_1_1134, 97E0). m736 fn_1_7AEC: switching four already-matched
  helpers from `HuVecF *` to by-value (plus an unused trailing int) kept them at 100% and
  took the caller from 48% to 99%. A helper the target inlines but yours calls: call a
  `static inline` copy of it. A lone `li rX,0; stw rX,slot` is `unused = ret = 0;`.
- Non-matching all-C pass on a big function: write the asm's repeated blocks out (no small
  `for (j<3)` loops over +0/+1/+2 model indices); unrolling alone took m734 fn_1_31E8 66→75%.
- Every non-matching function under ~95%: run `tools/logicchk.py <Rel> <unit> <fn>` (call
  order, float constants, ints, data symbols vs target). Fix real slips; write the target's
  duplicated blocks out rather than merging them (m734 fn_1_31E8 75→85%, calls identical).
  Mark such functions "needs an in-game test" in nonmatching_functions.md.
- COM AI functions repeat one block per COM level (x jitter frandmod(N), z half-step,
  stick from atan2). Decode one copy, write the C once with placeholders and expand it
  with a throwaway script; m762 fn_1_6348 (0x2EF8) came out 92% and logicchk-clean.
- `stfs/lfs` through a stack slot with no named local is `sqrtf` from math.h; if the static
  `_half/_three` doubles would add .rodata, copy m746's local `static inline` sqrtf under a
  new name (math.h's `extern inline` clashes) (m734 fn_1_824C).
- An HuAudFX play/stop whose result goes through a fresh saved register at each site: wrap
  it in a `static inline` helper under `#pragma auto_inline on` (m734 fn_1_9C5C).
- A discarded compare `work->time > (s16)60;` gives xor/srawi/and/subf/srwi.
- An `hsf->root->mesh.child[i]` walk with `strcmp(name, child->name)` reads HSF_OBJECT
  fields at 0x14 (childNum), 0x18 (child), 0x20 (base.pos.y).
- Swapping two loop counters (`i`/`j`) between nested loops changes the GPR order: try
  that before restructuring (m734 fn_1_824C).
- A switch whose last case returns and another case falls into it: the order of
  `case 4: return; case 7: ...` changes which branch targets the epilogue. m719 fn_1_68F8
  still has its case-4 beq going to the epilogue in the target; not solved.
- Jump velocity (`velY = g + g * ((-1 + sqrtf(1 + 8 * (H / g))) / 2)`): write it as one
  ternary straight in the call, `MgActorVelYSet(p->actor, (p->actor->gravity) ? ... : 0.0f)`,
  inside a block with `MGPLAYER *p = ...`. With `x`/`velY` locals the copies spill to the
  stack too early (m758 fn_1_7C88 matched only this way; m760 fn_1_6474 is likely the same).
- A float field as condition, `(f) ? a : b`, loads the field first; `f != 0.0f` loads the
  literal first.
- Locals declared in nested blocks get registers after the function's ternary temps. In a
  block, a later-declared array gets the lower stack address; a second block's arrays go
  below the first block's.
- `frandmod` returns u32: its float conversion uses the 0x4330 magic with no xoris. With
  xoris it was cast: `(s32)frandmod(10001) / 10000.0f` (m744's M744_RAND macro).
- A double constant like 0.9000000357627869 is a folded float*double: `1.2f * 0.75`.
- Ternaries passed straight as call arguments become saved-register temps, evaluated last
  argument first. Keep them inline; don't make them locals.
- An implicitly declared call (missing prototype) shifts register choices across the whole
  function, not only at the call. Add every prototype to the shared header first (m703
  Hu3DBloom*).
- A helper emitted at its own address and also inlined into a later caller, with one shared
  literal pool: wrap only its definition in `#pragma push` / `#pragma auto_inline on` /
  `#pragma pop` (m703 fn_1_43A0, fn_1_42D4). Use this when static inline + wrapper gives the
  wrong stack order. One push/pop block can hold a whole run of helpers and their callers
  (m740 player/team code: 6840, 74FC, 75C4, 76AC, 7B4C, 8840, 88A8 inlined into 7FF8/88C8).
  Signs a helper was inlined: its emitted body spills float/u32 params to the stack
  (`stfs f1, 0x8(r1)`), and a caller saves f-registers it never uses (the helper's float
  local whose code was folded away for a constant argument).
- A discarded `cntlzw/srwi` of a call result is a bare `MgSeqModeGet() == 5;` statement; a
  dead local adds a stack store instead (m740 fn_1_4AD0).
- Both branches of an if/else ending in `b` to the epilogue: put `return;` in each branch
  (m740 fn_1_6D98).
- `x = f() ? 1 : 0` puts `li 1` first after `bne`; `x = (f() == 0) ? 0 : 1` gives the
  target's `bne` to `li 1` with `li 0` falling through.
- `if (a || b || c) { g(); } else { g(); }` writes g twice; when the target has one call
  reached from both paths, it is one condition: `if ((all) || x == 3) g();`.
- `frame >= a + tbl[i].lo - 1` gives `subi` on lo then add; parenthesizing `(lo - 1)`
  reassociates the other way.
- Two ternary temps in one function can come out with their registers swapped (m703
  fn_1_5FC r21/r22); permuting declarations did not help. Leave it.
- GW_PLAYER 0x34 is a 32-bit decathlon score in MP7 (stw); m703 writes it through a cast
  macro until the GW_PLAYER layout is sorted out.
- Block-scoped locals go below (lower addresses than) all function-level locals, in order of
  appearance: use nested blocks to fix stack order. Declaration order sets the rest.
- `theta += M_PI/2` and `theta = theta + M_PI/2` give different fadd operand order.
- A macro argument that is a ternary is re-evaluated at each use (one saved reg each).
- An inlined helper's return value is a temp register picked before nested-block locals;
  a switch helper returning s16 avoids an extra extsh in the inlined caller (m736 fn_1_4098).
- `fmr` chain after `frsp` (f27 -> f26 -> f30) with extra saved float registers: copy the
  result through named locals, `t0 = atan2(z, x); t1 = t0; angle = t1;` (m736 fn_1_4F48).
- A loop that runs its body before the first check (no `b` to the condition) is a
  `do { } while (j < 2);`.
- `mulhw` by 0x78787879 then `srawi 3` is an integer `/ 17`; `x = (17 - n) / 17;` into a
  float local even though it looks pointless.
- Collision normal from MgActorColMapPolyGet (obj->0x104->0x8, index*0x30+0x24):
  `*(HuVecF *)((HSF_FACE *)poly.obj->mesh.face->data)[poly.triNo].nbt`.
- `a = b = 0` stores b first (also for globals: m758 `lbl_1_bss_4F0 = lbl_1_bss_4EC = 0`
  stores 4EC first). An s16 return kept with `extsh` at store and each use: the
  local is s32.
- `frandmod(10) - 5 + tbl[i]` keeps that order; `frandmod(10) + tbl[i] - 5` reassociates.
- Unsolved: `switch` whose empty cases compile to `cmpwi` with no `beq` (m707 fn_1_45AC), and
  `add r0, r0, rX` operand order for `tbl[grp * 2 + side]` (m707 fn_1_79C).
- Bitfields are MSB first: `extrwi rD, rS, n, b` reads bits starting at 32-b-n.

- Fragment workspace: `tools/fragbuild.sh <Rel> <dir>` builds include/REL/<Rel>.h from
  `<dir>/hinc.c` + structgen(`spec.txt`) + `hdecl.h`, and src/REL/<Rel>/<f>.c from
  `head_<f>.c` + `fn_<f>/*`; `tools/casmc.sh <Rel> <file> fn...` prints asm without
  prologue/epilogue/spills. Keep the workspace outside the repo.
- (m729 com.c, `-inline auto`) Inlined helpers that return a flag (any-bit-set over a
  list) leave the caller comparing a register nobody wrote (`cmpwi r29,1` with r29 never
  set) and the real result parked on the stack. MWCC does this by itself: write plain
  `a = helper(); b = helper2(); if (a == 1 && b == 0)` and reuse the same two variables
  for later results (`a = fn_1_C1AC(...)`), and it matches.
- A callee that opens with `stw r4,0x8(r1); lwz r3,0x8(r1)` takes a struct by value
  (`HuVecF pos`), and callers copy the struct into a stack temp first.
- `-inline auto` files (m715, m780): a static inline helper with by-value `HuVecF` params
  explains a temp built at one stack slot and word-copied to another (`lwz/stw` x3) before
  per-field use. A pointer kept in a saved register only to be passed (`addi r28,r1,X;
  mr r3,r28`): pass through a local pointer (`M780_RAIN *p = &tmp;`).
- Unused-call results: an `mr rX, r3` after a call can mean the prototype returns a value
  (m780: `MgSeq8PWinSet` returns u16). Fix the header, then recheck other users.
- A float call result held across a second call in one expression lands in the lowest saved
  float register: write the whole expression inline, not via a named local.
- Bool copied (`mr r25,r26; cmpwi r25`): `end = expr; end2 = end; if (!end2)`.
- `fabs(f)` gives `fabs; fmr`; `fabsf` adds frsp. Unused initialized float locals are
  still stored (folded constants) while the code uses literals (m780 RK4 `dt` locals).
- A double constant one ulp off (…1eb9 vs …1eb8): it was a folded division like `0.9 / 60.0`.
- `lbz; clrrwi 8; clrlwi 24; stb` is `field &= ~0xFF` on a u8 field, not `= 0`.
- A literal initializer `HuVecF v = {a, b, c}` is a template copy; per-field `lfs/stfs` from
  separate literals means `v.x = a; v.y = b; v.z = c;`.
- m760 float tests: `if (actor->gravity)` loads the field before 0.0f; `!= 0.0f` loads the
  constant first. A ternary stored straight into a field has no fmr; via a local it does.
- A float constant held in a saved register (f30 = 75) is a local (`dist = 75.0f;`). Two
  float locals in swapped saved registers: swap their declarations.
- A loop whose first test comes at the bottom with a down-counter is
  `i = 0; n = 7; do { ...; i++; n--; } while (n != 0);`.
- Two int counters on the stack instead of in registers: `s32 num[2]`. `!x;` as a statement
  gives cntlzw. `frandmod(2) * -1` gives mulli -1. `fabsf(x)` (math.h) adds the
  float stack round trip after fabs.
- MGACTOR jump code used across minigames (height H):
  `if (a->gravity) { x = 1.0f + 8.0f * ((100.0f * H) / a->gravity);
  velY = a->gravity + a->gravity * ((-1.0f + sqrtf(x)) / 2.0f); } else velY = 0.0f;`
- Unsolved (m780 sub.c fn_1_7274): target puts `frsp` before storing plain float locals
  x/z to the GX FIFO (computed args and y don't get it). Double params or double locals
  make it worse.

- (m791) A set of near-identical functions per button group: write one group, generate the
  others with a script, then fix the per-group quirks fchk shows (call order, which field).
- (m791) `li r3,0; bl frand`: the original passed 0 to frand. In that file only,
  `#define frand frand_prototyped` before the includes, `#undef frand` and `u32 frand();`
  after them, then call `frand(0)` (a cast to a function pointer gives bctrl).
- (m791) Winner star inline: `{ s32 playerNo = no; if (!_CheckFlag(0x10010))
  GwPlayer[playerNo].unk32 = 10; }` as a macro; each use gets its own saved register.
- (m791, m788) Float range test whose branches look inverted (`cror eq,lt,eq; bne` then
  `cror eq,gt,eq; beq`): `if (!(x <= 0.0f && x >= 640.0f)) return;` matched.
- (m791) A 4-byte zero in the middle of .data (before a string): `s32 lbl_1_data_XXX[1] = { 0 };`
  just before the function that owns the string. Check GXColor locals' alpha byte in rodump.
- (m728) Constant placement: `a + b + 1` compiles as `a + (b + 1)`; write `1 + a + b` to get
  `(a + b) + 1` (e.g. `17 + i * total + j`).
- (m728) An `(s32)` cast on an s16 register local drops its extsh in arithmetic.
- (m728) A float stored to an s16 field with `extsh` after `fctiwz` is `field = (s32)(expr);`.
- (m728) A param stored to the stack and reloaded into a saved register
  (`sth r3,0x8(r1); lha r30,0x8(r1)`) was copied into a local: `s16 i = no;`.
- (m728) A global indexed `(tbl + y*5) + x` is `tbl[8][5]` used as `tbl[y][x]`; a flat
  `tbl[y*5+x]` adds the index first.
- (m728) `li 1 / li 0` into a saved reg, then `extsh; cmpwi`, at each use of a two-field test
  is an s16 helper inlined (`if (helper(work, rock))`). Plain `inline` is not emitted when
  nothing calls it out of line; `#pragma auto_inline on` from the helper to the file end
  emitted it and inlined it into the callers (7D10, 7D48, 7E30 into 82C4).
- (m743) Helper inlined into later callers but also emitted: put `#pragma auto_inline on`
  before the helper; the pragma must still be on at the callers (it at the caller alone did
  nothing). Plain `inline` works only if something calls it out of line before its
  definition. Turn it off with `#pragma auto_inline reset` around callers that keep `bl`.
  A helper that did not inline even then: copy its body into the caller by hand.
- (m743) A template copied to a stack temp, its address in a register, then copied again is
  a compound literal (`x = (HuVecF){...};`) or a struct passed by value.
- (m743) A pointer-returning function whose NULL path has no `li r3,0`: `if (p == NULL) {
  return; } { ... } return p;`. A switch needs an explicit `case 0: break;` when the target
  has one. `a = b = 0;` stores one `li r0,0` twice (floats too: one `lfs`, m734).
- (m743) A double constant like 0x3FC99999A0000000 is a float literal in a double
  expression (`4.0 + 0.2f * sin(..)`), not `0.2`; the instructions are the same, only
  secdiff .rodata shows it.
- (m721) An emitted helper that is also inlined (no pragma needed): keep the full function
  and add a `static inline fn_X_inl` copy that callers use. Nested `_inl` copies work. Locals
  of each inlined copy get their own registers; their declaration order in the copy sets them.
- (m721) Ternary result kept in a saved reg and then `mr` into another: a local in the
  caller (`btn = c ? 0 : 0x100; helper_inl(com, btn, 0x100);`). A ternary written inline
  in a call or a `+` keeps only one register; an extra saved reg means it was inline.
- (m721) `fmr fN, f1` then `fsubs fN, fN, f0`: `a = rot; a -= i;`. A leaf that saves fewer
  GPRs than yours: `if (i != 180 || j != 180) { ...; return 1; } return 0;` and `if/else`
  instead of `x = c ? a : b`.
- (m721) Literal indices: `if (i == 0) a -= n[0]; else a += n[1];` loaded `0x10(r1)`
  directly, while `n[i]` indexes. Local array init after a load of another local: declare
  the other one first with its initializer.
- (m721) Struct-returning call through a temp: make the destination an array element
  (`pos[2] = fn(...)`). `-56.0*cos` stick math: copy m743's cpu.c helpers.
- (m721) fchk/fdiff can pass a wrong same-file float constant (lfs of 400 instead of 600):
  the REL byte check in check_all catches it; run it before each push.
- (m788) `if (p)` gives `cmplwi`; `p != NULL` gives `li r0,0; cmplw`. `(s32)frandmod(n) >= k`
  gives cmpwi (no cast: cmplwi). A float computed and stored to the stack but never read is a
  dead local; the real math used another value (fn_1_97A8).
- (m788) A callback typed to return s32 but with no `return` puts its value in r4 instead of
  r3: declare it `void` and cast where it is stored (`(M788_BLKFUNC)fn_1_8760`).
- (m788) A self-inlined recursive quicksort: K&R version inside `#pragma push` /
  `auto_inline on` / `pop`, with the swap helper defined after it so it stays a call.
  m766 h.c F41C is the same idea with a partition helper (s16 lo/hi, returns u16), used by
  a sweep-and-prune hit list (EEDC): copy h.c for any REL with HuMemDirectMallocNum'd
  0x1C/0xC-byte arrays and a recursive call passing 3 as the last argument.
- (m788) A function pointer called through a saved register needs an explicit local
  (`func = blk->func; func(blk, t);`). A stack-only `li r0,0` store is an unused
  `s32 unused = 0;` (s16 too).
- (m787) A top-tested loop whose `continue` jumps back to the test: `while (TRUE) { if (c)
  break; ... }` (a plain `while (c)` puts the test at the bottom).
- (m787) Including stdlib.h inlines `abs`; declare `int abs(int x);` to keep `bl abs`.
  math.h's double `sqrt(e)` recomputes `e` per use with no stack slot; `sqrtf` uses one.
- (m787) Three camera views written at 0x1C steps with constant offsets and per-call HuVecF
  copies: a `static inline` setter `(s32 no, HuVecF center, HuVecF rot, float zoom)` writing
  `work->camView[no]` (constant `no` folds into the offset). The struct had `camView[3]`.
- (m787) GPR order stuck after a few tries: a small script that permutes the local
  declaration order and runs fchk finds it in minutes (fn_1_7678, 5 locals).
- strs.py prints a newline as `\\n`; the bytes (0a) decide, so write `\n` in C.
- Filtering casm output with grep: filter only stack save/restore lines, or you hide real
  stores (`stw` to work fields) and chase phantom diffs.

- m714 (all from one big game.c, 54 functions):
  - Wrapping index `(count + idx + K) % (u32)count` with idx and count s32 gives
    `lwz count; lwz idx; addi; add; divwu`; other forms get reassociated.
  - Inlined locals sit below the caller's own locals, and a later inline's locals sit below
    an earlier one's. A stack Vec that sits lowest is a sign the code was in an inline.
  - An atan2 result that goes through two return copies came from two nested inlines.
  - `(expr) / 2.0` gives `fmul expr, 0.5` with expr first; `* 0.5` doesn't.
  - A string passed as `la lbl_1_data_X` must be declared `char X[]`, not `char *`
    (a pointer adds an lwz). A single `lwz lbl_1_data_X` is a `char *` object.
  - Each branch of an if/else that ends with a mode switch (`fn_1_140`) may need its own
    `return;`. A store of 0 to `a` then `b` with one constant load is `b = a = 0.0f`.
  - Unused locals still get their stores at -O0 (a charNo stored to the stack and never read).

- Call with an s32 arg but no `extsh` where the shared header says s16 (m764 Hu3D3Dto2D,
  CharFXPlay): don't change the shared header (it broke m740/m714). In that file only:
  `#define F F_s16` before the includes, `#undef F`, then redeclare F with an `int` param.
- C99 compound literals `v = (HuVecF){...}` give the template-copy-through-a-register
  pattern; `a = b = (HuVecF){...}` stores the rightmost first (m764).
- A pointer kept in a saved register only to pass a copied struct (`addi r23,r1,X; mr r3,r23`):
  `HuVecF pos = p->pos; HuVecF *posP = &pos; f(posP);`.
- `if (ptr)`/`if (!ptr)` give `cmplwi`; `ptr != NULL`/`== NULL` give `li r0,0; cmplw`. Float `if (x)` gives
  `fcmpu f31,f0`; `x != 0.0f` gives `fcmpu f0,f31`.
- Stack slot order of HuVecF/Mtx locals is not simply reverse declaration order: try a few
  orders by hand (m764 camera 4A28/4F40); permute.py over 6 lines takes minutes.
- `sqrtf(1200.0f)` from math.h shows as frsqrte plus three Newton steps on .rodata doubles
  (1200, 0.5, 3) with the `x > 0` test folded away; such a file needs real math.h first.
- Skip on sight: a function that inlines one loop helper several times with garbled results
  (uninitialized registers read, a loop that breaks without storing, m764 fn_1_7340). It is
  a compiler artifact of some inline we can't reproduce cheaply.

- (m773) `-inline auto` file: a caller that keeps a big helper as a `bl` while smaller ones
  inline needs `#pragma dont_inline on` / `#pragma dont_inline reset` around that caller only.
- (m773) Vector set through a pointer temp (`addi r29,r31,0x1c` then `stfs` to 8/4/0):
  `vec = &item->rot; vec->x = vec->y = vec->z = 0.0f;` (stores run z,y,x; `vec->x = vec->z = 0;
  vec->y = c;` gives z,x,y). A clamp whose constant sits in f31 is a float local
  (`max = 66.6f; if (v > max) v = max;`).
- (m773) A float compare with no `cror` where you expected `<=`/`>=`: the source breaks out
  (`if (a > b) break;` then the body), not `if (a <= b) {...}`.
- (m773) A register that is lower than all inlined temps (sound id `li r18,0x747`) is a
  compiler temp: write the ternary inline (`HuAudFXPlay(x < 0.0 ? 0x747 : 0x748)`).
- (m773) An inlined finder whose result is parked on the stack, with each later loop in fresh
  registers: put each loop's work/item/i in its own `{ }` block.
- tools/casmc.sh now keeps body stack loads (old grep hid `lwz rX,0x2c(r1)` lines).

- Params used only once stay in their stack slot (`stw r5,0x8(r1)` / `stfs f1,0x8(r1)`
  then reloaded); params used twice or more are moved to saved registers. Not a bug to fix.
- An inlined helper called with `&local` keeps that local in a register (the inliner
  substitutes it); `&arr[i]` stays on the stack. A dead branch inside an inline (constant
  flag) still reserves its temps' FPRs, so unused saved f-regs hint at inlined calls.
- Non-static `inline` functions are emitted only if a call comes before the definition.
  When the target has the function out-of-line AND inlined later, define it normally and
  add a `static inline` copy (`fn_i`) for the later callers (tools/inline_dup.py does it).
- A float function result held in a register above an inline's temps (`frsp f27` after
  `bl tan`) is an inline wrapper's return value: `len = dist / tanf(rad)` with
  `static inline float tanf(float x) { return tan(x); }` (m738 fn_1_2314).
- Odd float constants: 0x3C23D70B is `0.1f * 0.1f` (folded), and double 0x3FB99999A0000000
  is `0.1f` promoted (e.g. `fabs(x) < 0.1f`).
- A clamp that evaluates the inner min twice is `MAX(MIN(x, 1.0f), 0.0f)` with macros
  `MIN(a,b) ((b) < (a) ? (b) : (a))`, `MAX(a,b) ((b) > (a) ? (b) : (a))`.
- Stack: the first-declared aggregate gets the highest address.
- casm.py can
  fold `la r4,sym` + `lwz r3,0(r4)` into `lwz r3, sym` (it is a copy from sym): check the
  raw .s when an access looks odd.
- Swapped saved-GPR pairs that no declaration order fixes (permute.py found nothing in m738
  fn_1_6948) come from use counts; leave them after a few tries.

- A copy of a vector passed by address through a saved register (`addi r24, r1, off` ...
  `mr r4, r24`, the copy sitting below the function's compound literals) is an inline helper
  taking the struct by value: `static inline void f(OBJ *obj, HuVecF pos) { HuVecF *p = &pos;
  fn_1_81C(obj->seNo, p, 0, 1); }` (m763 h.c fn_1_E608). Passing seNo as a parameter instead
  adds its own register.
- `x / 4.0f` is a multiply by 0.25 with x loaded first; `x * 0.25f` loads the constant first.
- An s32 argument with no extsh where the header says s16 (CharFXPlay charNo, Hu3D3Dto2D
  cameraBit): `#define Fn Fn_s16` before the include, `#undef Fn` after, then re-declare Fn
  with an int parameter in the .c file.
- Stack one float slot short of the target in a big function: add a separate float local for
  a value the target spills (m763 player 2F5C `rate`). FPRs follow declaration order.
- Stack slots: a struct copy in the highest slot is a function-scope local declared first;
  inline by-value params take the lowest slots (m763 c.c 2314). `a = b = c = v` stores c first.
- A copy of a pointer param in a saved register (`mr r26, r22`) is an alias local
  (`M763_EFFSUB *s = sub;`); if `i` needs a higher register, declare it first (m763 g CC0C).
- A float argument loaded before an int one means the prototype lists the float first
  (Hu3DGLightSpotSet is (id, cutoff, spotFunc)).
- `fmul f1, f1, f30` (call result first) needs the other factor written inline, not as a
  named local: `sin(x) * (300.0f * t + 5.0f * RAND01())` (m763 g CDBC).
- Two `clrlwi` around a byte store: an s32 local with `(u8)` casts on assign and on store.
- Unused `sub->effect->work` chains spill to the stack: write them, they match.
- `(x == 0) ? 0 : frand() % x` written as an if/else misplaces the temp register; use the
  ternary in one assignment (m763 d 5540/63AC).
- Two separate ternary arms that both store one field (`a = (c) ? X : Y` with nested
  clamps): one assignment, not an if/else with two stores (m763 d 4C54).
- `a = b = 0` stores b first: `subMode = subTime = 0` gives stw 0x14, extsh, sth 0xC.
- A saved FPR holding a constant before a divide (`lfs f30, C; fsubs f29, f0, f30`) is
  an existing local assigned inside the expression: `gx = (vz = (vz = x - (vx = C1)) / (vx = C2))`.
  Saved FPRs are not colored: a new named local gets a new register and grows the frame.
- A jumptable one entry longer than your cases: add the empty `case N: break;`.
- A target `cmplwi N; bgt` jump table where yours compiles to a compare tree: add an empty
  `case K: break;` for a missing middle value (m767 f A24C needed `case 20:`). A compare tree
  that ends `cmpwi 4; b end` where the target has no case 4 beq: write `case 3: break;`.
- No extsh where yours has one before a call to an s16-param function: the target file saw
  an int prototype. Per file: `#define CharFXPlay CharFXPlay_s16Proto` before the includes,
  `#undef` after, then `s32 CharFXPlay(s32, s32);` (m767 d.c).
- Float operand order: `x / 4.0f` gives `fmuls x, c`; `0.25f * x` swaps. `if (f)` gives
  `fcmpu f, 0`, while `f != 0.0f` gives `fcmpu 0, f`. `ABS(a) < ABS(b)` evaluates b first.
- A template vector copied through a register pointer: `{ HuVecF back = {...}; dirP = &back;
  dir = *dirP; }` with `HuVecF *dirP` at function scope.
- .data order wrong only because a jump table sits before your tables: define the tables
  just before the first function that uses them, after the switch function.
- A function whose only diff is volatile registers spread across the whole body (m763 event
  FB8C) is not worth more tries: leave it NonMatching.
- Wrong float literals break the REL hash; extra trailing .rodata padding does not.
- Small functions that the target inlines but still emits (m786 com.c): put
  `#pragma auto_inline on` at the file top. The `inline` keyword drops the emitted copy
  (fchk "DIFF 0"). Only functions defined earlier get inlined; a call before the definition
  stays a `bl`. Keep one function out of inlining with `#pragma dont_inline on` before it
  and `#pragma dont_inline reset` after (forder --check then complains; harmless). If the
  inlined copy needs another register order, add a `static inline` _inl twin with the
  locals declared in a different order and call that one.
- `fn(expr)` passed straight as an argument gets an inline temp stack slot; a named local
  shifts the later slots instead. Stack off by 12 with three named locals: pass the calls inline.
- Locals zeroed at the top (`flag = 0; near = 0;`) are the target's `li rN, 0` runs.
- Function order sets .rodata pool order, so keep the target's function order even for
  functions that call later ones (add prototypes at the top).

- m770 lessons (one place, short):
  - `x * 0.5f` compiled as `fmuls f0, f0, fVar` both ways round; `x / 2.0f` gave the target's
    `fmuls f0, fVar, f0`.
  - `lha` then `extsh` before each call means an s32 local holding an s16 result.
  - `((s32)frand() & 1) == 0` gives cmpwi; without the cast it is cmplwi.
  - Float args loaded before int args (r4 used for a literal) means the floats come first
    in the prototype.
  - A local loaded and stored to the stack but never used: `work = obj->data; i = (s32)work;`.
  - Keep an explicit `HuVecF *vec` local when the target keeps the pointer in a register.
  - Data and jumptables are emitted next to the function that first uses them, so place
    each data definition between functions to get the target order.
  - When every float register is in use (f18-f31 saved), inline returns spill to the stack:
    `fmodf` shows as `frsp; stfs 0x14(r1); lfs`, and `x += M770Absf(fn())` with
    `static inline float M770Absf(float x) { return fabs(x); }` (the call as the inline's
    argument) gave the target's three stack temps where a separate local did not.
  - An inlined helper whose return value is passed straight on: write the call as the argument
    (`res = fn_1_D460(&pos, Inline(player, NULL, NULL))`); a separate local adds a register.
  - Two `player->motReq = ...; motSpeed = ...` blocks that each get a fresh callee register
    (r23, r22, ...) are a static inline setter; plain stores of locals are written out.

### Tricks found on m769/m770 (Dec 2026)

- `x / 2` compiles to `fmuls d, x, 0.5` with the constant second; `x * 0.5f` and
  `0.5f * x` both put the constant first. Use `/ 2` when the target has `fmuls fX, fY, f0(0.5)`.
- A float function whose params spill floats (`stfs f1,0x8(r1)`) before the `mr` of its
  pointer params takes the floats first: `fn(float a, float b, float *p, float *q)`.
- Two nested loops whose counters are in swapped registers: swap their declaration order.
  Several locals in the wrong registers: the first declared gets the highest register.
- A call result passed through an extra `mr` (`mr r19,r28; mr r20,r19`) needs a named local:
  `bits = inline(...); Fn(mdlId, bits);`. Same for `bit = fn_1_1244(no); fn_1_1338(bit, ...)`.
- A param spilled to the stack and reloaded (`stw r3,0x8(r1); lwz r3,0x8(r1)`) means the
  function is short of registers; adding the missing local elsewhere usually brings it back.
- An unused `work = obj->data` is stored to the stack; one kept in a register as well comes
  from `i = (s32)work;` (m770/m769 fn_1_C1C4).
- Chained assignment `player->grpId = grpId = HuSprGrpCreate(2);` and moving `s32 i;`
  second fixed a register order (m769 f.c D40C, m770 e.c D878).
- A local holding an s16 return that the target `extsh`es at each use is an s32, not
  HUSPR_GROUPID. Missing prototypes show up as `lfd` args and `mr` in place of `extsh`.
- Hu3D hook functions are `(HU3D_MODEL *model, Mtx *mtx)`; use `MTXConcat(*mtx, m, m)`.
- `fabs(s) > 0.1` written inline gives `fabs` with no frsp; `static inline double
  Absd(float x){return fabs(x);}` gives fabs + fmr.
- `switch` whose waiting cases `return 0` and whose end sets `ret = 1`: write
  `default: ret = 1;` as the last label and `break` in the waiting cases.
- Data and string literals are emitted where their function is compiled: define a table
  right before the first function that uses it, after the function whose jump table or
  string must come first (m769 d.c lbl_1_data_A40 after fn_1_AB20).
- Read float tables from the bytes, not the asm's `.float 1e-45` text: small ints stored in
  a float table print as denormals (m769 d.c lbl_1_data_808 kinds/ids).
- `tools/structoffs.py game/hsfformat.h HSF_OBJECT` prints a header struct's offsets
  (path is relative to include/). HSF_OBJECT `mesh.curr.pos` is at 0x40, `mesh.base.pos` at 0x1C.
- `tools/portO.py` ports a sibling file when bss/data names clash (libmatch map first).

### Tricks found on m772 (Dec 2026)

- fchk reports DIFF where only the target's anonymous `@lit` names differ from our table
  names (m705 5C48 etc.); the REL checksum is the real test.
- An unpooled duplicate literal (m705 10.0f): `__declspec(section ".rodata") const float
  x[1] = { 10.0f };` defined after the function that uses it, `extern` before. A plain
  non-static const goes to .data. An unreferenced zero word: a plain `const float = 0.0f`.
- fchk checks functions one by one, not their order. Before setting a file Matching, run
  `ninja`: a "m7xx.rel: FAILED" checksum with sections the same size means a function sits
  in the wrong place (m772 d.c had empty fn_1_B298 and fn_1_D95C before fn_1_AF54).
- A float literal kept in a callee-saved FPR across a frand call: assign it to a float local
  first (`dx = 150.0f; ... dx * rand`). `a = b = 270.0f` stores b first.
- Dead `stw rX,0x8(r1)` = an assigned, unused local (`player = &work->player;`). A computed,
  unused `cntlzw` = an expression statement (`other->type == 11;`).
- `t = (a - b) / 500.0` wrong: try `t = a - b; t /= 500.0;`. fmod through a temp:
  `t = fmod(...); a = t;`. `bgt skip` loops: `if (x > lim) continue;`.
- Non-static helpers aren't auto-inlined: copy the body into a static inline and keep the
  original function as it was.
- Missing prototypes lose `extsh` (Hu3DModelShadowMapReset): add a local prototype.
- Tools: `insfn.py <file.c> <snippet.c>` inserts or replaces functions in address order;
  `fnsub.py <file.c> <fn> <old> <new>` replaces text inside one definition;
  `cinit.py <Rel> <unit> <sym> --fmt "{fff}ii{fff}fffff"` prints a struct-array initializer
  (4 bytes: f float, i int, x hex, p pointer; 2 bytes: h s16, H u16; 1 byte: b hex, c s8;
  {} nested; leftover bytes print as a comment, often an unreferenced count like m736's 145).
  MGSEQ_PARAM's first word is `s16 maxTime; u8 timerPos`, so use h then a 'b'-sized field.

### Tricks found on m764 (Dec 2026)

- A local with an initializer that runs mid-function (`GXColor c = {...}` copied straight
  from rodata, no temp pointer) = a declaration in an inner `{ }` block. A compound-literal
  assignment `v = (HuVecF){...}` goes through a temp and a pointer register instead.
- Stores through the parent (`cpu->eff.pos = pos`) vs a cached pointer (`eff->pos`) change
  the base register; match whichever the target uses, per statement.
- `x = *(cond ? &a : &b);` with no pointer local when the target never copies the pointer.
- Direct `GXWGFifo.f32 = v;` writes when GXPosition3f32 makes temps.
- After fchk passes, still run secdiff: a compound literal's rodata template holds its
  constant fields (m764 9B38 z = -1800, not -900) and fchk does not see template values.
- Inlined area loops that also exist as a real function: wrap that function in
  `#pragma auto_inline on` / `reset` (it must be defined before the caller).
- Renaming header fields breaks other files of the REL: run a full `ninja` before fchk loops.

### Tricks found on m765 (Dec 2026)

- `MtxPtr src = Hu3DData[id].mtx;` then `src[0][3]`: indexing `Hu3DData[id].mtx[..]` directly
  changes the codegen.
- Nested ternary clamp `((v) > (max) ? (max) : (v) < (min) ? (min) : (v))` gives the target's
  branch shape, with stack temps when registers run out.
- Jump tables for a REL live in the auto_..._data.s split (`jumptable_1_data_XXX`); logicchk
  lists them as a symbol diff, which is expected for compiler-made tables.
- `cond ? NULL : &a[n]` fails to compile in a macro used with `->`: cast NULL to the type.

### Tricks found on m729 (Dec 2026)

- Inlined-and-emitted chains: one `#pragma auto_inline on` region must hold every callee
  and the caller (callees first). Sign of a missing inline: the caller is short and has a
  `bl`; sign of a wrongly inlined one: `stw r3,0x8(r1); sth r4,0xc(r1)` param spills.
- fmul operand order with a call result: `sin(..) * (4.0f + frandmod(6))` (no temp).
- Load order: split `a = x->c; a -= x->d;` to put the first load first.
- A discarded `p != NULL;` statement reproduces dead subf/or/srwi code.
- Stack slots: the variable declared first gets the higher address (swap declarations).
- `static const HuVecF` locals give a direct `la` to rodata; init order follows declaration.
- Empty `case N: break;` arms are often needed for the target's compare tree or jump table.
- Twins copied from another REL: check every float in secdiff (m729 902C used 650/1300
  where m743 had 400/1200; fchk can't see constant values). Write thirds as 13.333333f.

### Tricks found on m744 (Dec 2026)

- Check with `fchk.py`, not `fdiff ... | grep '^[-+]' | wc -l`: a function missing from the
  compiled object prints "not in compiled object" and counts as 0 differences.
- `tools/datadump.py <Rel> <file> <section> <off>...` prints one target table as f32/s32/text
  for copying into C (local array initializers, strings).
- Inlined-and-emitted chain of 4 (m744 6224 inlines 2764 and 2BFC, which inline 5DC0, which
  inlines 2934): wrap each helper's own definition and each caller in its own
  `#pragma auto_inline on` / `reset` pair. Plain non-static `inline` inlined fine but the
  emitted copies disappeared (no out-of-line caller).
- Spill slots of an inlined helper's locals follow its declaration order; registers in its
  standalone copy did not change when only the spilled locals were reordered.
- -O0 file with math.h statics (0.5/3.0 doubles at .rodata 0x0) but whose header skips
  math.h: put a copy of math.h's `extern inline sqrtf` (with its `static const` _half and
  _three, inside `#pragma cplusplus on` / `reset`) under another name at the file top.
- Inline atan2 in -O0 code, two shapes: volatile result in a stack slot (main 43CC), or
  `atanVal = atan2(x, z); return atanVal;` with `if (0.0f == z)` returning the constants
  directly (player.c; an extra `angle` local adds one `fmr`).
- Floats used in two switch cases with separate registers: declare them inside each case's
  block. A compare tree ending in `cmpwi rN, 4; b end` is an empty `case 3:`.
- s16 pan/volume from a float: `pan = 64.0f + 16.0f * t;` then clamp with if/else if.
- `return x >= 1024;` makes the srawi/subfc form; `if (x >= 1024) return 1; return 0;` the branch.

### Tricks found on m706 (Dec 2026)

- fchk OK on every function is not enough: two functions out of order still break the REL.
  fchk now prints `ORDER:` when the order differs; also confirm with `sha1sum` of the REL.
- Big function with r17-r31 in use: an inlined copy of a small helper (static inline duplicate
  of its body) adds the helper's locals as registers.
- Call result kept in a callee-saved register: give it a named local (`char *hook = ...`).
- `s32 x` from an s16-returning call gives extsh; `s32` held across calls gives the stack spill.
- Pointer argument computed after the float arguments: the original prototype has the
  pointer last, e.g. `(float z, float dist, HuVecF *out)`.
- Float registers follow declaration order (first declared gets f31); split
  `tz = -speed; tz *= k;` when the target negates first.
- Unused locals that the target stores to the stack (`param = &player->param`) stay in.
- A function body inlined into a later caller (camera lerp 12B0 inside 1370): call a
  static inline copy of it, keeping the real function as is.
- Unused return value of a u16 function stored without extsh: declare the local `u16`.
- `if (f() == 0) { }` gives cntlzw; `if (f() != 0) { return; }` gives cmpwi/bne.
- Calls to camlib functions with float args need the prototype in scope, otherwise the
  floats go as doubles (lfd).
- A rodata object with a trailing zero (size 0x34 for 4 HuVecF): declare it as a flat
  `float[13]` and cast, so the section size matches.

### Tricks found on m742 (Dec 2026)

- fchk does not check data. A const struct with a wrong tail (`320, 480, 16, 40` left as
  zeros) still gives 37/37; only the REL sha1 caught it. Compare whole-REL sha before docs.
- If splits give main.c the whole .bss, define every bss symbol there (reverse order),
  sizes from the `.skip` lines in build/.../asm/main.s; a size-8 slot is a `[2]` array.
- `if ((p->pos.y += p->vel.y) >= lim)` keeps the sum in a register (no reload after stfs);
  same for `(p->pos.y -= 5.0) > -40.0`.
- `cmplwi` on a bitmask test means the field is unsigned (u32 unk350).
- fabs kept as fmr: `static inline double Absd(float x){ return fabs(x); }` and pass the call
  result directly: `Absd(fn(a,b)) > 15.0`.
- One-case switch (`beq +8; b`): `switch (mode) { case 0: mode++; break; }`.
- A second inlined copy of the same helper in one function can swap its two stack slots;
  a changed declaration order broke the other users, so left as is (6 diffs, NonMatching).

### Tricks found on m790 (Dec 2026)

- Writing a minigame from scratch: dump the target to one compact line per basic block
  (`la`/`r3=W` folding, float constants inline), draft about 8 functions per file in
  /tmp, then concatenate in address order and let addprotos/forder do the rest. Expect 60-70%
  matching on the first build when struct offsets come from the asm.
- A function that refers to `__float_nan`/`__float_huge` uses `sqrt` (double, math.h), not
  `sqrtf`: two references per call.
- logicchk "N calls target, fewer compiled" with an init loop: the target inlined an
  existing creator function. Copy its body into a static inline that returns the pointer.
- `cmpwi` on `frand() & mask` or `frandmod(n)` compares means a cast: `(s32)(frand() & 0x30)`.
  A signed int-to-float constant (4503601774854144.0) in logicchk means `(s32)frandmod(...)`.
- In MP7 RELs the collision frame clear is `fn_800821B0()`, not ColDirtyClear.
- Near-misses left by a first pass are often cheap (m790 went 67 to 80 in one sitting). Check
  these first: local declaration order for swapped stack slots; `a = b = 0` store order;
  `!f` for a float compared to 0 with the field loaded first; `x / 2.0f` when the target
  multiplies the field first by 0.5; an extra local the target passes straight (`tz`); an
  array smaller than it looks (frame size off); index-then-add order `(&a[3])[i]`.
- A `mr` chain (`mr r25,r30; mr r24,r25; stw r24`) after a pasted creator block means the
  block is an inline that returns the pointer: `x->lite = M790_ThrowLiteCreate(i);`. Block
  locals that sit in ascending order (first declared lowest) are an inline's locals too.

### Tricks found on m786 (Dec 2026)

- `tools/asmline.py <Rel> <unit> [fn...]` prints the target one basic block per line with
  int-to-float and rodata floats folded to `#value`. Dump the whole unit once to /tmp and
  read it by line numbers; that is the m790 "from scratch" dump as a tool.
- A target that inlines many small helpers (m786: about 20): put `extra_cflags=["-inline
  auto"]` on the file in configure.py and write plain calls. One helper the target inlines
  but never emits gets a `static inline` (forder.py stops on it: move a function by hand).
- MGSEQ hooks are `void fn(s16 mode, s16 time)`; even the init hook takes both.
- `GwSystem` byte 0x16 has no field: `((u8 *)GwSystem.boardWork)[2]` (a header macro).
- Compile errors show one at a time; loop on `ninja <obj> | grep "^#"` and fix fast. A
  130-function file went from first build to 106/130 in about 25 fixes.
- A matching sibling file (com.c) built on an old partial struct: rename its fields to the
  full struct by sed and re-run fchk on it; it must stay at its count.

## Optimized files (-O4,p)

- Not every file is -O0. Signs of the optimizer: unrolled fixed-count loops, loop counters
  in `mtctr`/`bdnz`, values kept in r28-r31 across calls, few stack reloads.
  `python3 tools/optscan.py <Rel>` guesses per function. Build such a file with
  `Object(..., cflags=cflags_rel_opt)` (-O4,p -schedule off -opt nopeephole). m789 mixes
  them: camera/stage/light are -O0, main/player/prop/effect are optimized.
  tools/optlevel.py rebuilds flags wrongly for cflags_rel_opt files: ignore it there.
- Stack slots go in reverse declaration order (last declared gets the lowest offset).
  Registers still follow declaration order; permute.py fixes most swaps.
- When declaration order changes nothing, the variable itself is the fix: use another
  counter (`j`, `k`) for one loop, or reuse a variable for a later value. m789 fn_1_16E8
  needed a brute-force over which name holds the counter/count/player number in each loop
  (script it: three nested shell loops over names, keep the one where fchk says OK).
- Init order shows as `li rA,0; mr rB,rA`: the `li` one was assigned first.
  `for (i = 0, num = 0; ...)` vs `num = 0; for (i = 0; ...)` swaps them.
- `int i` instead of `s32 i` dropped the initial guard of an unrolled loop.
- `s32 x = frame - 251;` makes the compare signed (cmpw); keep the expression inline for cmplw.
- Index `tbl[(u32)(i + 1) % 5]` in an unrolled loop: the unsigned modulo keeps the base
  register of the folded index separate (signed `%` CSEs it into the wrong register).
- A call whose result is stored with `extsh` before `sth`: the prototype returns s32/int at
  that call site. If another (-O0) file needs the s16 prototype, declare it per file, not
  in the shared header.
- A call result used in a compare with an inline (sqrtf): put the call in a temp first.
- A small function that callers repeat inline (with `-inline noauto`): write the loop
  out in each caller and keep the function as a normal one.
- Split .data starts must be 8-aligned (MWCC objects have .data align 8); otherwise the REL
  grows by 8 bytes and the hash fails (129 OK). Move the boundary and make the object extern.
- Strings and string-pointer tables that nobody references still belong to main.c; put
  them after the last function so they land after the jump tables.
- (m710) A local array `player[4]` filled by a loop and then used in a chained
  `p[0]->x = p[1]->x = ... = 1` stores in the wrong order and drops the array: write the
  store as a loop too. A clamp `(v < 0) ? 0 : (v >= 127 ? 127 : v)` whose target computes
  into r0 then `mr`s the result needs a separate temp `v` (not the result variable).
- (m710) `GWVibrateGet()` inline gives cmpwi, `GwCommon.vibrateF` gives cmplwi.
  `frandom(OSGetTime() & 0xFFFFFFFF)` gives `li r0,-1; and`. An MgSeq frame handler with
  sequential `cmpwi/bne` is an if/else-if chain, not a switch. Pass omOutView(NULL).
- (m710) Unrolled 4-player calls (`MgScoreBoxDispSet(p0->box,1); ...p3`) matched only as
  eight explicit statements, not loops. A double `beq` to one label is
  `if (A && B && x != y) { if (x != y) {...} }`.
- Filler .bss gaps (a 4-byte hole between known variables): define unreferenced dummies in
  the right place in the reverse-order list.

## Header notes

- GW_PLAYER is padded to 0x110 at the end; `rand8` is s32 in main.h.
- MP7 differs from MP6 in gamework.h: GwPlayer 0x0C..0x0D are a byte plus bitfields
  (`unk0D_2` is read by m785), not MP6's s16 masuId; GwSystem 0x0C is bitfields
  (`unk0C_6` = 8-player mode), not storyChar.
- mic.h has `HuMCListenerCreate`/`HuMCListenerKill` (mic minigames like m785).
- hu3d.h: MP7 `Hu3DLLightSpotSet(mdlId, lightId, float cutoff, GXSpotFn)` (fixed in m787).
- structgen.py knows HUMC_CONTEXTID/CALLBACK, HU3D_MODELID/LIGHTID, HUSPR_GROUPID, HUWINID sizes;
  add others to its SZ table or with a `size NAME N` line in the spec.
- MgActor uses the MP6 layout (colGroundAttr at 0x90); MgPlayer offsets match MP5/MP6
  (subMode 0x26, mode 0x28, timer 0x2C, actor 0x3C).
  MGACTOR: pos 0x50, rotY 0x68, gravity 0x6C. MGPLAYER: omObj 0x8, motNo 0x10.
- actman.h gained (m760): MgActorRotYSet, MgActorPosSetRaw, MgActorVelYSet,
  MgActorVecChaseAlways.
- score.h: `MgScoreValueIntSet`, `MgScoreUnitSet`. actman.h: `MgActorColMaskSet`.
- configure.py: `-inline noauto` is in cflags_rel only. Adding it to the game/board/zlib/
  libhu flags breaks main.dol (and so all 130 hashes).

- A compare like `if (dir.x != 0.0f || ...)` loads the constant first; the target's
  `lfs var; lfs 0.0` order comes from `if (dir.x || dir.z)` (m765 fn_1_9504).
- `x / 2.0f` and `0.5f * x` differ: `lfs x; lfs 0.5; fmuls` is `x / 2.0f` (m765 fn_1_9C1C).
- An s16 parameter that is only stored needs to be declared s16, or an extra extsh appears;
  check the argument order against which register gets stored first (m765 fn_1_9A18).
- A switch that the target compiles to a jump table but ours to a compare chain: add empty
  case labels (they map to the default target) until MWCC picks a table. m765 fn_1_8B14 had
  cases 0/10/20/30/40 and needed `case 21: case 31: case 40: break;`; cases 1..9 did not work.
- A .data jumptable at the end of a file's .data range belongs to the next file: if secdiff
  shows a missing jumptable object, move it in splits.txt (m765 j.c to k.c).
- Stack layout by scope (m776 ObjectSetup/8590): function-level aggregates get the highest
  addresses, then inner `{ }` blocks in order, then inlined functions' locals (each later
  inline lower). Small structs (GXColor) and spilled scalars sit below all arrays/vectors.
  An aggregate whose `= {...}` copy happens mid-function lives in a block opened there.
  A static inline's parameter is spilled to the stack (stw/lwz pair right after the load).
- A local Mtx44 that overlaps the next Mtx on the stack was declared `Mtx` and cast
  (`*(Mtx44 *)&proj`) for C_MTXOrtho/GXSetProjection (m776 8590).
- Missing `extsh` on an s16 argument means the callee has no prototype: include its header
  (m776: Hu3D3Dto2D is in game/hsfex.h).
- A ternary whose outer result lands straight in a register while the inner ones spill is
  `if (a) x = ...; else x = b ? c : d;` (m776 8590 tex).
- Ring index `addi rX,rX,1` then `% 32` from rX: write the for-increment `idx++, idx %= 32`.
- A switch inside a loop whose cases jump to a post-switch `b exit`: write `return;` after the
  switch (m776 AC44). `!a || !b` gives `li 1; if (a && b) li 0`.
- `x += (x < 0x7FFFFFFF)` is the branchless saturating increment (xor/srawi/and/subf/srwi).
- Constant initializers are emitted before pointer initializers in a declaration list; put
  `s32 x = -1` lines first to get that order (m776 11424).
- omVibrate with an s32 first argument: `#define omVibrate omVibrate_s16` before the includes,
  then `#undef omVibrate` and an s32 prototype after them (m776).

- logicchk "symbols" count too low with a matching "mulli N" gap: the original indexed the global
  array every time (lbl[i].f), not through a pointer local. Swap the pointer for direct indexing.
- Big GX draw hooks: write the whole function from a section-by-section read of the asm, then
  check calls/consts/symbols with logicchk; compare the cmpwi/cmplwi order with
  grep -o "cmpl\?wi r[0-9]*, 0x0" on both listings to catch signed/unsigned slips.

## Next run starts here

- m777 is all-C (Dec 23): 746 of 746 functions in C, data in C, 247 match. Fixed Dec 24 like
  m779/m781: the game (9) and library (2) static inits and the library finaliser are
  registered in .ctors/.dtors, the heap size is game rodata 0x290 (0x80000) and the heap kind
  lib rodata 0x7D0 (1) instead of m702's leftovers, and the Hu3DModelObjPosGet wrapper
  (fn_1_1DF58) returns pos. m756 game.c still does not register its static inits.

- Engine REL lessons from m779 (Dec 24):
  - `obj->eventId &= ~(u32)(1 << ch);` compiles to `andc` like the target; without the u32 cast
    MWCC emits nor/and (m748, m756 and m777 still have the uncast form in their channel-off
    functions).
  - Singleton constructors that store `(this+0x10)-0x10` and list loops match once every copy
    the asm shows is a separate local: `M779_SPRITES *self = spr; M779_LISTENER *base =
    &self->listener;`, and for list walks `{ LINKNODE *f0 = head.prev; LINKNODE *f1 = f0; it = f1; }`
    with the loop's next step in its own block. Initialise flags and counters after those copies.
  - A 3-float vector filled from a double expression (atan2/sin results) matches through a
    `static inline void VecSet(HuVecF *v, double x, double y, double z)` helper.
  - Particle hooks: give the init loop and the update loop separate data pointers.
  - The library tail of an engine REL can hold more files than m777's: m779 has shadow,
    scorebox, sub1 (score box icon row), executor_c, post, sub2 (2D sprite manager) and
    thread; the startup and subthread $Id strings end sub1's rodata.

- Engine REL lessons from m777 (Dec 23):
  - m777 (four boats race, two rowers per boat sharing one pad: the lower player number on
    the main stick, the other on the C stick) is the sixth engine REL and the first with eight
    players. scorebox.c is really scene_shadow.cpp (its $Id is at the top of its rodata);
    the three engine $Id strings (startup, subthread, thread) sit at the end of that unit's
    rodata here, not in post.c.
  - The game's thread object is 8 bytes bigger than m784's (OSThread is followed by two
    words before the stack pointer); with m784's layout every game field after the thread was
    off by 8 and post.c lost two matches.
  - A function whose body also shows up expanded inside a caller: MWCC in C never emits a
    plain `inline` function out of line, so write the out-of-line function and a
    `static inline` copy for the caller (fn_1_8A64 uses copies of fn_1_8838, 88B8, 8970, 89BC).
  - callcheck does not cover library calls: scorebox called `tan` with no math.h, MWCC took it
    as returning int and the C built and ran the wrong maths. Include "math.h" in any file
    that calls tan/sin/cos/atan2/sqrt.
  - The group-order helpers (m782 fn_1_8BB8 to 8F00, m777 fn_1_9330 to 9678) match once the
    three loops use three counters (i, j, k); m782 still has the one-counter version.
  - Two-player boats come from fn_1_9678 (GwPlayerConf grpNo sort), so a boat's pair is
    order[2b] and order[2b+1].

- Repair found Dec 20 (after m782): the old prototype clean-up script had also emptied about 20
  m702 library functions written later in the same session (model wrappers and their
  attribute init, the hooked model object, the player object, the pad check, vector frees and
  the random wrappers). They compiled, so nothing caught it, and m782 copied them. Restored
  from the asm in m702, m782 and the m701 port. Check new or ported C with
  `python3 tools/callcnt.py <Rel> <file> [lo hi]`: it lists functions whose C calls something
  fewer times than the asm (unrolled tree recursion also shows up; an empty body is the alarm).

- Porting pitfall found Dec 20 (m748): libport renames only what the libmatch map covers.
  A call in the reference REL's lib to one of its own game functions keeps the reference's
  name, and MWCC accepts it as an implicit declaration, so the port builds and calls an
  unrelated function. m748's lib called six m702 game addresses (vector inserts, thread
  start and yield, timer set-up). `tools/callcheck.py` now catches both forms (no prototype,
  or a shared file calling a game function its original asm never names) and runs at the
  end of `tools/check_all.sh`. After a port, map the reference's game-side callees by hand:
  compare the bl lists of each mapped lib function in the two builds' asm.

- Eight-player minigames (MgDataTbl type 8; REL names from include/ovl_table.h, which is
  inferred but fits m784 being two players per board): m707, m777, m778, m779, m780, m781,
  m782, m783, m784, m789, m790, m791. Not yet in C: m779, m781, m783 (all C++ engine
  RELs). `tools/libplan.py <Rel>` (Dec 22) counts identical-mnemonic twins in each finished
  engine lib: m777 441 of 746 functions have a twin (best m784/m702, 435), m779 398 of 808
  (best m748, 390), m781 433 of 702 (best m784/m702, 430), m783 462 of 753 (best m784, 453).
  So port the lib from m784 for m777, m781 and m783, and from m748 for m779.
  `tools/portlib.sh <NewRel> [RefRel]` (Dec 23) runs libplan, libmatch and libport in one
  step and writes src/REL/<NewRel>/lib.c.port next to (never over) lib.c, listing the
  reference functions with no twin to drop or graft.

- Engine REL lessons from m748 (Dec 20):
  - m748 (four players on rides on a round field catch floating items for points while
    flyers drop feathers that knock them back; a pie of the scores shows the standings) is the
    fifth engine REL. No math.c; .ctors 0x28 (six game sinits, three lib sinits).
  - Library: libmatch against m702 maps 484 functions; port it, drop the 63 m702-only ones,
    then graft camera layout from m784 and two vector helpers from m782. Grafts can carry a
    wrong call: three vector inserts came over as fn_1_1368 (a game function in m748) and only
    broke once game.c's prototypes reached the header, so grep the original lib asm for each
    callee of a grafted function before trusting it.
  - The game file has no partner REL; write it from asm. At -O0 most helpers are inline
    copies, so write the inline once (M748_PushApart, M748_RotZXY, M748_ScoreLayout) and call
    it from both the out-of-line function and its users.
  - A const table copied into a local (lwz/stw pairs from a rodata label) is a struct copy:
    wrap the array in a one-field struct (M748_F4, M748_S4, M748_HITPTS).
  - mg_status's "Data in C" needs every lbl_1_data_ symbol defined somewhere; a forward
    `extern M748_PTMF lbl_1_data_N;` with no definition keeps the REL off the all-C list.
  - post.c's rodata starts with the three engine $Id strings (startup, subthread, thread);
    keep them as one 0xB0 char array at the top of post.c.
  - Whole REL all-C in about 85 minutes (game 204 functions, 105 match; post 31, 19 match).

- Engine REL lessons from m784 (Dec 20):
  - m784 (four boards of six pictures on a split screen; two players per board walk along it
    and press the button shown on the spot they stand by; the first board to clear all its
    spots knocks the other sides out) is the fourth engine REL.
  - new_rel's splits overlapped; write splits.txt by hand from the .ctors list and rename
    `__exec_table` and `ObjectSetup` (find ObjectSetup through _prolog's bl).
  - Library: port m701's lib with libmatch/libport, drop the classes m784 lacks, then graft
    what is missing from another REL (77 camera layout and character functions came from m782
    with tools/libmatch maps against m782).
  - post.c from m701 ports by order alone: the 15 thread functions sit in the same order, so
    a hand-made name map plus libport works; run `tools/addprotos.py <rel> post` after.
  - Every global a later file needs (bss pointers, PTMF labels) must be defined once in C;
    put an `extern` near the first use and the definition in the file that owns it.
  - A colour the symbol splitter cut to one byte (`lbl_1_rodata_9FC` size 0x1) has its other
    three bytes in the gap object after it; read the gap before writing the GXColor.
  - Whole game file all-C in about 35 minutes (220 functions, 138 match on the first pass).

- Engine REL lessons from m701 (Dec 20):
  - m701 (stars fall on a music stage; walk or jump onto the xylophone bars, drums and piano
    keys while catching the five coloured notes; first to all five wins) is the third engine
    REL. Setup took the m702 library through tools/libmatch + libport and dropped the 59
    functions m701 does not have; the computer pad class (12578-12E1C) was new and written from
    asm. scorebox.c and post.c came from m782.
  - The game code (0-DC50) is 13 files split at the .ctors static inits; each ends with a
    sinit that sets `lbl_1_bss_N = fn_1_2680(30); lbl_1_bss_N+4 = 0.27240694f;`.
  - Classes with several bases keep one vtable array; the second and third vtable pointers
    are `tbl + 4` and `tbl + 8` (or + 6 and + 10 for the minigame object), and each has asm
    thunks `subi r3, r3, ofs; b fn` that match.
  - An inlined base constructor (for example the instrument base fn_1_9038, inlined into the
    bar, drum and piano constructors) is a `static inline` helper called from all of them.
  - Write fabs as `x < 0.0f ? -x : x` (fneg/fmr), sqrt as MSL sqrtf (the frsqrte loop).
  - Struct returns: `HuVecF fn(STAR *, HuVecF)` gets the hidden return pointer in r3.
  - Whole game file all-C in about 1.5 hours (244 functions, 146 match on the first pass).

- Engine REL lessons from m782 (Dec 20):
  - m782 (two rows of five cards turn in front of each player; stop both rows on the same face
    to find the three pictures shown, first to find all three wins) is the second engine REL.
    lib.c, post.c and executor came over from m702 with tools/libmatch + libport (renumbered
    symbols); the library differences were the camera layout functions (C694-D6F8), the event
    dispatcher (184BC-19188, a multimap of member-function handlers) and no camera_ut1/hook
    object. m782 has a scorebox.c (the score box class) where m702 has math.c.
  - Four game files, split at the .ctors static inits (2298, 2FE0, 8B38): controllers and the
    factory; the object lists and ObjectSetup; stage, doors, stations, card table and the
    characters; the group order sort (MSL std::sort, partition and selection sort as plain C).
  - Idioms that match at -O0 (also raised m702 game 52 -> 80 of 180):
    - `if (ptr)` and not `if (ptr != NULL)` (the latter compiles to li r0,0; cmplw).
    - vector frees through `static inline void *VecData(V *v) { void **p = &v->data; return *p; }`
      and a matching VecFree, used as `if (vec && VecData(vec)) VecFree(vec);`.
    - member-function pointer state changes as `{ PTMF next = lbl; obj->state = next; }`.
    - a destructor that tests a member's address first: `if (&obj->member) {...}`.
  - fn_1_EFF8 (__ptmf_cmpr) returns 1 when the two member-function pointers DIFFER.
  - The factory's players are 0x54-byte stations, but the controllers take the 0x78-byte
    character (event id 3) as M782_GPLAYER; the factory casts.

- Engine REL lessons from m702 (Dec 20):
  - m702 (four players knock each other off a round stage; a blob rises through 720 bubbles that
    warp the screen) is the first of the 34 "engine" C++ RELs. About 465 functions are a shared
    library (heap, new, camera, camera_ut0/ut1, chara_motion, debug, event, game_object(_man),
    linknode, minigame_core, mt19937, random, sphere, startup, subthread, thread, timer). Each
    library .cpp's rodata starts with its RCS `$Id: file.cpp,v ...` string, which shows where one
    file ends. All of it is in src/REL/m702DLL/lib.c (one file for now), math.c and post.c.
  - No compiler flag set reproduces the library (tried -O0 to -O4,p/s, nounroll, GC/2.6). lib.c
    uses cflags_rel_opt; the game file uses the default -O0 and matches about a third as is.
  - std::map/set (MSL __tree), std::vector, std::list and the priority queue are written once
    as generic C helpers; include/REL/m702DLL_vec.h holds the vector grow/reserve/insert inlines.
  - Game files are delimited by the static inits in .ctors. Each file starts with the same four
    constants (3600, 0.27240694, 500, 180) in its own bss.
  - this-adjust thunks (`subi r3, r3, ofs; b fn`) are asm with nofralloc under __MWERKS__ and
    plain C otherwise; they match exactly.
  - objdiff's report.json leaves out fuzzy_match_percent when it is 0, so mg_status.py now counts
    a function with no percentage as written if a .c file of the REL defines it.
  - WARNING: a script that drops duplicate local prototypes must only match top-level lines
    (regex starting `^[A-Za-z_]`). An earlier version also matched indented calls such as
    `    fn_1_F4B0(ptr);` and silently deleted 240 of them from lib.c (fixed in this run).
  - tools/addprotos.py mangles header lines shaped like `x = fn_1_...(...);`, so keep inline
    helpers out of the REL header (that is why m702DLL_vec.h exists).
  - GX enums: read them from the raw numbers (GX_CC_* C0=2, RASC=0xA, RASA=0xB, ONE=0xC,
    KONST=0xE, ZERO=0xF; GX_SRC_VTX=1; compare LEQUAL=3, GREATER=4, ALWAYS=7; GX_LO_NOOP=5).

- C++ REL lessons from m704 (Dec 20):
  - m704 (running on four turning drums: gaps, sliding barriers, lifts and pop-up blocks come
    round from behind) is the m717/m723 framework: sub1, sub6 and sub8 libraries matched as is;
    main, camera, players, drums, track and the flying item written from asm.
  - The splits hid a file: secdiff .rodata of sub4 showed 0.0f, pi, 180.0 and the int magic a
    second time, so resplit.py made dust.c (the two dust particle classes plus the lane tables
    that sub5 reads).
  - Track pieces with two vtables: the piece's own at +0x4 and an interface at +0x10 whose
    slots point at `subi r3, r3, 0x10; b fn` thunks. Write the thunks as `asm` functions with
    nofralloc (exact match) and a plain C version under `#ifndef __MWERKS__`. Keep the
    combined vtable as one `void *x[10]` array and point the interface at `&x[3]`.
  - A class with a member object: its ctor runs the member's ctor first (here a 4-byte memset
    of a collision body), then the body's memset of the whole member; the dtor shows
    `addi r0, r31, ofs; cmplwi; beq` pairs for the member and its own member. Nest the member
    as a struct and give it a static inline dtor taking del 0.
  - The deleting dtor is also inlined into the update that deletes the piece; write the body as
    a static inline taking del and call it with 1 there.
  - A getter chain of three float registers (load, copy, local) and the s16 two-stack-slot
    model getter did not come out exactly with any inline shape tried; they leave a few lines
    per function and are noted in the Notes column.
  - `if (scale > 0.0f)` loads the literal first; the target's `cror; beq skip` form with the
    field loaded first is `if (!(scale <= 0.0f)) { ... }`. `if (data->scale)` for `!= 0.0f`.

- C++ REL lessons from m723 (Dec 20):
  - m723 (boat on a river: one player steers, three fire water cannons at its barrels) is the
    m717/m747 framework: sub1 math and sound from m717 sub1, sub3 collision from m747 sub2 with
    a 64-entry manager and u16 flags, sub9 ptmf from m717 sub6, camera indexed from m717.
    main ported with libmatch+libport from m717 main (ObjectSetup, base, hook model, stage
    model loader); the rest (players, cannons, boat, shots, banks, scenery, splash particles)
    written from asm, one file per sitting, about 30 functions each.
  - Write the classes that are only used through pointers (boat, swimmer, shot) as small
    placeholder structs in the header while writing their users, then replace them when the
    owning file is written; nothing else changes because the offsets stay put.
  - A pointer to a by-value copy (`addi rX, r1, tmp; lwz r3, 0(rX)`) before an element copy is
    `tmp = Getter(obj); p = &tmp; v = *p;`; register order still differs (an inline in the
    original), so it gets close but not exact.
  - `x / 16.0f` is emitted as `* 0.0625`; a 0.0625 literal multiplied after another product
    came from a division.
  - A function that is also inlined elsewhere but allocates registers differently in the
    standalone copy: keep the inline for the callers and give the function its own body (or a
    second inline with another declaration order).
  - `!p` and `if (p[j])` instead of `== NULL` / `!= NULL` when the header's NULL compiles to a
    `li r0, 0; cmplw` pair.
  - MWCC can read a register it never set (fctiwz result left on the stack, or a GwPlayer
    index); write what the code means and say so in a comment and in the Notes column.

- C++ REL lessons from m717 (Dec 20):
  - m717 (dart blowpipe with the microphone) is the m724 framework again: sub1 math and sound,
    sub4 collision and sub6 ptmf port straight from m724/m747. Its players reuse m724's walk
    script (9 action PTMFs, a 0x14 action list); the host in sub5 has its own copy of the same
    script engine, so the player code in sub2 was a template for sub5.
  - Element-wise float stores through `addi rA, rB, ofs; addi r0, rA, 4` are the VecStore
    macro (`((float *)&dst)[1] = src.y`), not plain `dst.y = src.y`.
  - A `switch` with a single case explains `cmpwi; beq L; b end` where an `if` gives `bne end`.
  - A local aggregate of PTMFs or pointers to data is a zero template copied from rodata, then
    one store per element; write `T a[n] = {{0}}` and assign each element.
  - Local declaration order decides stack slots: if the stack offsets of two locals are
    swapped, swap their declarations.
  - A struct sized with a trailing u8 needs explicit padding when the memset size says so.
- C++ REL lessons from m724 (Dec 20):
  - m724 is the m747/m754 framework (base 0x10, vtable at 4, new/delete fn_1_3C5C/3CBC); sub1
    is m747's math and sound lib with an extra z-range pair on the two 3D sound calls, sub3 is
    m747 collision, sub2 is m712's camera, sub7 m713's ptmf asm. Port those first, then write
    the players and crates from asm.
  - A member that is itself a small class (a 0xD4 player body, a 0xF8 brain with two COLOBJs)
    shows as a 4-byte memset of each COLOBJ in the ctor, `addi rX, this, ofs; cmplwi` checks in
    the dtor, and an out-of-line dtor function per member class. Nest real structs for them.
  - Passing a by-value copy's address to a call (`addi r28, r1, X; mr r4, r28`) came from an
    inline that takes the HuVecF by value and does `HuVecF *p = &v; fn(this, p, f)`.
  - A non-static function whose body also shows up inlined elsewhere: put the body in a static
    inline and make the function `return Inline(this);`.
  - Dumping compact asm per function to /tmp/<rel>/ (lis/addi folded to `la`) and reading it
    once was enough to write a 31-function file in one pass that compiled first time.

- C++ REL lessons from m713 (Dec 20):
  - m713 is m712's framework (MgSeq, object list in lbl_1_bss_0, vtable at the END of each
    class): sub3 is m712 sub1 (math and sound), sub5 is m712 sub2 (camera), sub4 is m747 sub2
    (alloc and collision), sub7 is m750's ptmf asm. Port those with libmatch+libport first.
  - `x / 2` gave the target's `(100 * s)` then `* 0.5` order where `* 0.5f` loaded 0.5 first
    (m713 F5E4, ECC4).
  - A switch with one jumptable entry per case needs every case written out, even when the
    bodies repeat (F5E4: 8 cases, three distinct bodies).
  - Two loops over the same array that keep their pointers in different registers need two
    pointer locals (particle hook DE08); `if (x <= 0.0f) continue;` gave cror + beq.
  - A HuVecF array member stored as `addi base; addi +4` (not folded to one offset) matched
    as `((float *)&arr[i][j])[1]` (E178, ECC4).
  - Matrix stack slots follow declaration order in reverse (last declared gets the lowest
    slot); a constant kept in f31 across a call is a float local (`back = 720.0f`).
  - `default:` written first in the source when the target's default body comes right
    after the compare chain (E7CC).
  - GX enums in this SDK: GX_TEVREG0 = 1, GX_CC_C0 = 2, GX_CA_A0 = 1; GXSetZMode's 1 is
    GX_LESS. Check the li values rather than guessing names.
  - Still open: a byte-wise GXColor copy from rodata with an lis per byte and no clrlwi (E178);
    `const u8[4]` and field-by-field GXColor both add clrlwi.
- C++ REL lessons from m750 (Dec 20):
  - File ends: the .ctors only mark files with a static initializer. Also look for a second
    `0.0f` (or other) float literal in .rodata (each file pools its own) and for .data padding
    to an 8-byte boundary after a vtable (m750 deck/result/table/sparkle files). Strings used
    by a later file's pointer table belong to that later file.
  - A non-static `inline` function is only emitted when it is called before its body; when the
    target has the function AND an inlined copy (m750 fn_1_8290, fn_1_BA5C, fn_1_C044), write the
    function normally and a `static inline` twin for the caller that inlines it.
  - An inline called with expression arguments (`Get(lbl_1_bss_0.game, tbl[seat])`) gives the
    param registers and the return-value `mr` that a plain local assignment does not (7EC4).
  - Inline getters spill their params and return temps to the stack when a big function runs
    out of registers (r17 reached): that is the same inline, not a different one (FD4, D1F4).
  - `if (data->scale)` (float truthiness) loads the field first; `!= 0.0f` loads 0.0 first.
  - A pointer-chain vector copy `addi rA; mr rB,rA; mr rC,rB` matched with an inline holding
    `HuVecF *p; HuVecF *b; HuVecF *a = src; b = a; p = b;` (5E98, EA1C).
  - A by-value struct arg passed on as a pointer (`fn(&pos)`) points to an inline
    `static inline void Set(HuVecF pos) { fn(..., &pos); }` (sound, hand and sparkle calls).
  - `0.0f + (x * 1.0f) / 640.0f` with every constant loaded means an inline whose params are
    those constants (fn_1_3FA8's M750_ScreenRatio), not a literal expression.
- C++ REL lessons from m747 (Dec 20):
  - Twins: m754's main lib (1B68..3224, alloc 40F4..41A4), sub1 camera and sub2 collision port
    with libmatch+libport; check the struct sizes (m747's COLOBJ is 0x50 with s16 flags,
    its camera work has one camera of 0x70).
  - A sound helper that takes `HuVecF *pos` in the callee is really `HuVecF pos` by value when
    callers copy the vector to a stack temp and pass its address (m747 34BC/3850/3B24/3EC8).
  - Params used once stay on the stack (`stw r3,0x8(r1)`), so a camNo or seNo read once is not
    a missing register.
  - `(127 * (1 + x)) / 2.0f` is the target's `fmuls 0.5` loaded after the left side; `* 0.5f`
    loads 0.5 first (also fixed m733 C138).
  - `if ((t -= 1/60.0f) < 0)` reuses the result register; separate statements reload it.
  - A one-element `s16 mdl[1] = {0}; mdl[0] = x;` is the target's lhz/sth from rodata then store.
  - Inline setter for a PTMF (`static inline void StateSet(T *this, M747_PTMF s)`) puts the
    copy below the case's block temps (m747 91D8).
  - Struct copy through a pointer chain (`addi rA; mr rB,rA; lwz/stw`) as an inline
    `{ HuVecF *p = src; *dst = *p; }` gave the target's register order where a block local did not.
  - A local struct initialised from rodata and then overwritten (`axis = {0,-50,0}; axis.x = ..`)
    matched as a named const global assigned at that point when slot order needed it (m747 C838).

- m774Dll: all-C. d.c NonMatching (A728/ABD8/B260, register only); rest Matching.
  M774_OBJWORK in the header is d.c's object work (0x2B8); d.c's M774_BLOCK is a trap door.

- m769Dll, m770Dll, m771Dll, m706Dll: done (whole). Their headers name the shared player structs.

- m790dll: all-C (84 functions, main NonMatching, 80 match).

- m786dll: all-C (main 106/130 match, com 30/30).

- C queue is done apart from m759dll (no configure.py entry). Its text is 0x2E000 bytes, and
  fn_1_1AA8 alone is 0x254FC bytes (about 38,000 instructions, 328 Hu3DModelPosSet calls; a
  scripted Kuri sequence). Not a one-session job; needs a generator approach if ever tried.
  m776's "Data in C: no" is its three 0x2D0-byte rodata tables kept as extern const by rule.
  m712dll, m754dll, m733dll, m747dll, m750dll, m713dll, m724dll, m717dll, m723dll, m704dll, m702DLL, m782DLL, m701DLL, m784DLL and m748DLL are all-C; leftovers in nonmatching_functions.md.
  Next: the four eight-player engine RELs left (m777, m781, m783 from m784's lib; m779 from m748's), via `tools/portlib.sh <Rel>` then callcheck. m775dll is 180 KB of code like m759; skip... Then byte-matching leftovers; m771 f F030 (99.39%) is a
  register colouring swap that local declaration order does not move (81 orders tried).

- m776dll: all-C (all 62 functions in C, main NonMatching). ObjectSetup 99.98% stack slots only;
  ACC/2240/41EC/BE94 83-88% with calls, constants and symbols matching (need an in-game test);
  FC6C keeps its three 0x2D0-byte rodata tables as extern const.

- m763dll: done apart from d 6E00, event FB8C and j 11CC4 (register or volatile swaps only);
  not worth a session.

- m765dll, m766dll and m764dll: all-C (see minigame_log.md); leftovers are listed in
  nonmatching_functions.md.

- Big missing functions often inline helpers that already exist as standalone C in the same
  file (m728 fn_1_8A9C inlined six of them). Spot them by their constants and loops, copy
  them with tools/inline_dup.py, and the function is mostly glue (m728: 97-99% first try).
- When a script splices code by `index('void fn_X(OMOBJ')`, it can hit the prototype and
  duplicate the file ("data object redefined"). Anchor on `...)\n{` and assert the order.
