#!/usr/bin/env python3
# Generate padded C structs from a spec:
#   struct NAME SIZE
#   OFF TYPE NAME[ARR]
#   end
#   pre <C line>        (emitted after the struct typedef names, before the bodies:
#                        function-pointer typedefs that use `struct X_s *`)
#   size <TYPE> <bytes>  (size of a type the table below lacks; pointers are always 4)
#   raw <C line>        (emitted in place)
# Writes the typedefs to stdout. Usage: python3 tools/structgen.py spec.txt
import re, sys
SZ = {'s8':1,'u8':1,'s16':2,'u16':2,'s32':4,'u32':4,'float':4,'HuVecF':12,'OM_CAMERA_VIEW':0x1C,
      'GXColor':4,'HU3D_MOTIONID':2,'Mtx':0x30,'MGPLAYER_MODE_FUNC':4,
      'HUMC_CONTEXTID':2,'HUMC_CONTEXT_CALLBACK':4,'HU3D_MODELID':2,'HU3D_LIGHTID':2,'HUSPR_GROUPID':2,'HUWINID':2}
out = []
PRE = []
decls = []
cur = None
def flush(name, size, fields):
    lines = ['struct %s_s {' % name]
    pos = 0
    for off, typ, nm in sorted(fields):
        if off < pos:
            sys.exit('overlap in %s at 0x%X %s' % (name, off, nm))
        if off > pos:
            lines.append('    u8 unk%X[0x%X];' % (pos, off - pos))
        if nm.startswith('{'):
            # bitfields: OFF TYPE {a:1,b:1,...}
            for part in nm.strip('{}').split(','):
                bn, bw = part.split(':')
                lines.append('    %s %s : %s;' % (typ, bn, bw))
            lines[-1] += ' // 0x%X' % off
            pos = off + SZ[typ]
            continue
        m = re.match(r'(\w+)((\[\w+\])*)$', nm)
        base, arr = m.group(1), m.group(2)
        n = 1
        for a in re.findall(r'\[(\w+)\]', arr):
            n *= int(a, 0)
        t = typ.rstrip('*')
        esz = 4 if typ.endswith('*') else SZ[t]
        lines.append('    %s %s%s; // 0x%X' % (typ, base, arr, off))
        pos = off + esz * n
    if pos > size:
        sys.exit('%s too big: 0x%X > 0x%X' % (name, pos, size))
    if pos < size:
        lines.append('    u8 unk%X[0x%X];' % (pos, size - pos))
    lines.append('}; // %s size 0x%X' % (name, size))
    decls.append('typedef struct %s_s %s;' % (name, name))
    SZ[name] = size
    out.append('\n'.join(lines))
for line in open(sys.argv[1]):
    line = line.split('#')[0].strip()
    if not line:
        continue
    p = line.split()
    if p[0] == 'struct':
        cur = (p[1], int(p[2], 0), [])
    elif p[0] == 'end':
        flush(*cur)
        cur = None
    elif p[0] == 'pre':
        PRE.append(line[4:])
    elif p[0] == 'size':
        SZ[p[1]] = int(p[2], 0)
    elif p[0] == 'raw':
        out.append(line[4:])
    else:
        cur[2].append((int(p[0], 0), p[1], p[2]))
print('\n'.join(decls) + '\n' + '\n'.join(PRE) + '\n\n' + '\n\n'.join(out))
