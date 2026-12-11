"""Set up a fresh REL that contains the shared camera library and port b.c into it.

Usage: python3 tools/libsetup.py <Rel> ["Minigame mXXX"]
Runs new_rel, finds the library with libmatch (reference m773Dll b.c), splits the REL into
main / b (library) / c (rest; omitted if the library ends the code), ports b.c with
libport --extern-bss and prints the fchk summary. Prints names libport could not map:
those functions differ in this REL and need writing by hand.
"""
import json, re, subprocess, sys
root = '/home/claude/marioparty7'
rel = sys.argv[1]; comment = sys.argv[2] if len(sys.argv) > 2 else f'Minigame {rel[:4]}'
def run(*a, check=True):
    r = subprocess.run(a, cwd=root, capture_output=True, text=True)
    if check and r.returncode: sys.exit(f'{a} failed:\n{r.stdout[-2000:]}{r.stderr[-2000:]}')
    return r.stdout + r.stderr
run('python3', 'tools/new_rel.py', rel, comment)
run('python3', 'configure.py'); run('ninja')
run('python3', 'tools/libmatch.py', 'm773Dll', 'b', rel, 'main', '--map', f'/tmp/{rel}.json')
funcs = sorted(json.load(open(f'/tmp/{rel}.json'))['funcs'].values(), key=lambda n: int(n[5:], 16))
syms = open(f'{root}/config/dll/rels/{rel}/symbols.txt').read()
def size(n): return int(re.search(rf'^{n} = .text:0x\w+; // type:function size:0x(\w+)', syms, re.M).group(1), 16)
start = int(funcs[0][5:], 16); end = int(funcs[-1][5:], 16) + size(funcs[-1])
sp = open(f'{root}/config/dll/rels/{rel}/splits.txt').read()
tend = int(re.search(rf'REL/{rel}/main.c:\n\t.text\s+start:0x\w+ end:0x(\w+)', sp).group(1), 16)
args = [f'main=A0', f'b={start:X}'] + ([f'c={end:X}'] if end < tend else [])
print('split', args, f'lib end {end:X} text end {tend:X}')
run('python3', 'tools/mksplit.py', rel, *args)
run('python3', 'tools/apply_split.py', rel)
run('python3', 'configure.py'); run('ninja')
run('python3', 'tools/libmatch.py', 'm773Dll', 'b', rel, 'b', '--map', f'/tmp/{rel}.json')
print(run('python3', 'tools/libport.py', f'src/REL/m773Dll/b.c', f'/tmp/{rel}.json', f'src/REL/{rel}/b.c', '--extern-bss'))
out = run('python3', 'tools/fchk.py', rel, 'b', check=False)
print('\n'.join(l for l in out.splitlines() if not l.endswith(' OK')))
