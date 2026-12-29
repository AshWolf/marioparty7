#!/bin/sh
cd /home/claude/work/gsrc737 && ./build.sh && cd /home/claude/marioparty7 && ninja build/GP7E01/src/REL/m737DLL/game.o 2>&1 | grep -B6 -A1 "Error" | grep "^#" | grep -v "File:\|-----" | head -6
