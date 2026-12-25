#!/bin/sh
# lc_all.sh REL UNIT OUT : logicchk every function, keep only ones with differences
cd /home/claude/marioparty7
grep -o "^\.fn fn_1_[0-9A-F]*\|^\.fn [A-Za-z_]*" build/GP7E01/$1/asm/REL/$1/$2.s | awk '{print $2}' | xargs -P8 -I{} sh -c "python3 tools/logicchk.py $1 $2 {} > /tmp/lc_$1_$2_{}.txt 2>&1"
: > $3
for f in /tmp/lc_$1_$2_*.txt; do grep -q "no differences found" $f || { echo "=== $(basename $f .txt)"; cat $f; } >> $3; done
rm -f /tmp/lc_$1_$2_*.txt
grep -c "^===" $3
