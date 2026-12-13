"""Find functions of one REL that already exist in a Matching file of another REL.

Usage: python3 tools/twinfind.py <Rel> [--min N] [--ratio R] [--fn fn_1_A,fn_1_B]
Compares each function's mnemonic sequence (registers, offsets and symbols ignored)
against every function in other RELs' split asm whose .c file is Matching in configure.py.
Prints, per function of <Rel>, the best twin (exact, or similarity >= 0.9) and where its
C source is, so it can be copied and renamed instead of decompiled. --min skips functions
with fewer than N instructions (default 12). --ratio lowers the similarity cut (default 0.9),
e.g. 0.6 to find a near twin worth adapting; --fn limits the search to the named functions.
"""
import difflib, glob, os, re, sys
root = '/home/claude/marioparty7'
rel = sys.argv[1]
mn = int(sys.argv[sys.argv.index('--min') + 1]) if '--min' in sys.argv else 12
cut = float(sys.argv[sys.argv.index('--ratio') + 1]) if '--ratio' in sys.argv else 0.9
only = set(sys.argv[sys.argv.index('--fn') + 1].split(',')) if '--fn' in sys.argv else None
cfg = open(f'{root}/configure.py').read()
matching = set(re.findall(r'Object\(Matching, "REL/([^"]+)\.c"', cfg))
def funcs(path):
    out = {}; cur = None
    for l in open(path):
        m = re.match(r'\.fn (\w+)', l)
        if m: cur = m.group(1); out[cur] = []; continue
        if l.startswith('.endfn'): cur = None; continue
        if cur and '*/\t' in l:
            ins = l.split('*/\t', 1)[1].split()
            if ins: out[cur].append(ins[0])
    return out
mine = {}
for p in glob.glob(f'{root}/build/GP7E01/{rel}/asm/*.s') + glob.glob(f'{root}/build/GP7E01/{rel}/asm/REL/{rel}/*.s'):
    mine.update(funcs(p))
lib = {}
for p in glob.glob(f'{root}/build/GP7E01/*/asm/REL/*/*.s'):
    r, f = p.split('/')[-2], os.path.basename(p)[:-2]
    if r == rel or f'{r}/{f}' not in matching: continue
    for n, seq in funcs(p).items():
        lib.setdefault(tuple(seq), []).append((r, f, n))
bylen = {}
for k in lib: bylen.setdefault(len(k), []).append(k)
hits = 0
for n, seq in sorted(mine.items(), key=lambda x: int(x[0][5:], 16) if x[0].startswith('fn_1_') else 0):
    if len(seq) < mn or (only and n not in only): continue
    t = tuple(seq)
    if t in lib:
        print(f'{n:14} {len(seq):5}  exact  ' + ', '.join(f'{r}/{f}.c {m}' for r, f, m in lib[t][:3])); hits += 1; continue
    best = (0, None)
    for L in range(int(len(t) * cut), int(len(t) / cut) + 1):
        for k in bylen.get(L, []):
            sm = difflib.SequenceMatcher(None, t, k, autojunk=False)
            if sm.quick_ratio() <= best[0]: continue
            q = sm.ratio()
            if q > best[0]: best = (q, k)
    if best[0] >= cut:
        r, f, m = lib[best[1]][0]
        print(f'{n:14} {len(seq):5}  {best[0]:.2f}   {r}/{f}.c {m}'); hits += 1
print(f'{hits} of {sum(1 for s in mine.values() if len(s) >= mn)} functions have a twin')
