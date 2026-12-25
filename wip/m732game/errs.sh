#!/bin/sh
cd /home/claude/marioparty7 && ninja build/GP7E01/src/REL/m732DLL/${1:-lib}.o 2>&1 | grep -E "^#   |^#    [0-9]+:" | grep -v "Too many" | head -${2:-12}
