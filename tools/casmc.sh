#!/bin/sh
# Compact target asm: prologue/epilogue dropped, body kept whole (see casmc.py).
# usage: tools/casmc.sh <Rel> <file> fn...
cd "$(dirname "$0")/.."
exec python3 tools/casmc.py "$@"
