#!/bin/sh
MAX=${MAX:-FFFFF} sh /home/claude/m732work/build.sh; cd /home/claude/marioparty7 && ninja build/GP7E01/src/REL/m732DLL/game.o 2>&1 | grep -E "^#" | grep -v "^### \|File:\|------\|Too many" | head -${1:-12}
