#!/usr/bin/env python3
"""Print the real field offsets and size of a struct as the compiler lays it out.
usage: structoffs.py <header-include> <TYPE>   e.g. structoffs.py REL/m769Dll.h M769_PLAYER
Parses the typedef's top-level field names from the header, compiles offsetof() values with the
project's REL compiler (needs a configured build), and reads them back from the object."""
import sys, re, subprocess, os, struct, tempfile
inc, typ = sys.argv[1:3]
text = open('include/' + inc).read()
end = text.index('} ' + typ + ';')
start = text.rindex('typedef struct', 0, end)
body = text[text.index('{', start) + 1:end]
fields = []
depth = 0
for line in body.split('\n'):
    code = line.split('/*')[0].split('//')[0]
    if depth == 0:
        f = re.search(r'([A-Za-z_]\w*)\s*(\[[^\]]*\])*\s*;\s*$', code)
        if f and '(' not in code:
            fields.append(f.group(1))
        f2 = re.search(r'\(\s*\*\s*(\w+)\s*\)\s*\(', code)
        if f2: fields.append(f2.group(1))
    depth += code.count('{') - code.count('}')
d = tempfile.mkdtemp()
src = os.path.join(d, 'o.c')
with open(src, 'w') as fp:
    fp.write('#include "REL/nomath.h"\n#include "%s"\n#define offsetof(t, f) ((int)&((t *)0)->f)\n' % inc)
    fp.write('int __offs[] = { sizeof(%s), %s };\n' % (typ, ', '.join('offsetof(%s, %s)' % (typ, f) for f in fields)))
cmd = ['build/tools/wibo', 'build/tools/sjiswrap.exe', 'build/compilers/GC/1.3.2/mwcceppc.exe', '-nodefaults', '-proc', 'gekko', '-align', 'powerpc', '-enum', 'int', '-fp', 'hardware', '-Cpp_exceptions', 'off', '-nosyspath', '-RTTI', 'off', '-multibyte', '-DMUSY_TARGET=MUSY_TARGET_DOLPHIN', '-i', 'include', '-i', 'build/GP7E01/include', '-DBUILD_VERSION=0', '-DVERSION_GP7E01', '-DNDEBUG=1', '-O0,p', '-inline', 'noauto', '-char', 'unsigned', '-sdata', '0', '-sdata2', '0', '-pool', 'off', '-DMATH_EXPORT_CONST', '-lang=c', '-c', src, '-o', os.path.join(d, 'o.o')]
r = subprocess.run(cmd, capture_output=True, text=True)
if r.returncode:
    print(r.stdout[-2000:], r.stderr[-2000:]); sys.exit(1)
def section(path, want):
    e = open(path, 'rb').read()
    shoff, = struct.unpack('>I', e[0x20:0x24]); shentsize, shnum, shstrndx = struct.unpack('>HHH', e[0x2E:0x34])
    hdrs = [struct.unpack('>IIIIIIIIII', e[shoff + i * shentsize:shoff + i * shentsize + 40]) for i in range(shnum)]
    strtab = hdrs[shstrndx]
    for h in hdrs:
        name = e[strtab[4] + h[0]:].split(b'\0')[0].decode()
        if name == want:
            return e[h[4]:h[4] + h[5]]
b = section(os.path.join(d, 'o.o'), '.data')
vals = struct.unpack('>%dI' % (len(fields) + 1), b[:4 * (len(fields) + 1)])
print('sizeof 0x%X' % vals[0])
for f, v in zip(fields, vals[1:]):
    print('0x%03X %s' % (v, f))
