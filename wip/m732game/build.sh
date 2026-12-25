#!/bin/sh
# Join head.h + fragments (address order, up to MAX hex if set) + tail.c into game.c
W=/home/claude/m732work
out=/home/claude/marioparty7/src/REL/m732DLL/game.c
max=${MAX:-FFFFF}
{ cat $W/head.h; python3 $W/genprotos.py >/dev/null; cat $W/protos.h; echo; for f in $(ls $W/fn/*.c | sort); do b=$(basename $f .c); [ $((0x$b)) -le $((0x$max)) ] && { cat $f; echo; }; done; [ -f $W/tail.c ] && cat $W/tail.c; } > $out
