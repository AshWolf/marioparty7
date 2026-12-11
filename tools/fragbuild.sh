#!/bin/sh
# Build a REL's header and C files from a fragment workspace.
# usage: tools/fragbuild.sh <Rel> <workdir>
#   <workdir>/hinc.c + structgen(<workdir>/spec.txt) + <workdir>/hdecl.h -> include/REL/<Rel>.h
#   <workdir>/head_<f>.c + <workdir>/fn_<f>/* (sorted)            -> src/REL/<Rel>/<f>.c
# Missing hinc.c/spec.txt/hdecl.h parts are skipped; no header is written if all three are missing.
set -e
rel=$1; w=$2
R=$(cd "$(dirname "$0")/.." && pwd)
guard=$(echo "$rel" | tr a-z A-Z)_H
if [ -f $w/hinc.c ] || [ -f $w/spec.txt ] || [ -f $w/hdecl.h ]; then
  h=$R/include/REL/$rel.h
  { echo "#ifndef $guard"; echo "#define $guard"; echo
    [ -f $w/hinc.c ] && cat $w/hinc.c && echo
    [ -f $w/spec.txt ] && python3 $R/tools/structgen.py $w/spec.txt && echo
    [ -f $w/hdecl.h ] && cat $w/hdecl.h && echo
    echo '#endif'; } > $h.tmp
  mv $h.tmp $h
fi
for d in $w/fn_*; do
  f=${d##*/fn_}
  [ -f $w/head_$f.c ] || continue
  out=$R/src/REL/$rel/$f.c
  { cat $w/head_$f.c; for x in $(ls $d | sort); do echo; cat $d/$x; done; } > $out.tmp
  mv $out.tmp $out
done
