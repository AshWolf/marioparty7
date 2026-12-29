#!/bin/sh
# build until clean or the same first error twice
prev=""
for i in 1 2 3 4 5 6 7 8 9 10; do
  out=$(/home/claude/work/gsrc737/mk.sh 2>&1 | head -6)
  [ -z "$out" ] && { echo CLEAN; exit 0; }
  [ "$out" = "$prev" ] && { echo "$out"; exit 1; }
  prev="$out"
done
echo "$out"
