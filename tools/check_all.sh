#!/bin/sh
# Full build check before a commit/push. Fails if ninja fails (a failed REL link leaves the
# old .rel in place, so counting OK lines alone can pass on a stale file: m740 was pushed so).
cd "$(dirname "$0")/.." || exit 1
python3 configure.py >/dev/null || exit 1
if ! ninja >/tmp/ninja.log 2>&1; then
    grep -i "FAILED\|error\|Caused by" -A2 /tmp/ninja.log | head -20
    echo "NINJA FAILED"; exit 1
fi
n=$(build/tools/dtk shasum -c config/GP7E01/build.sha1 2>/dev/null | grep -c 'OK')
echo "$n OK"
[ "$n" = 130 ] || exit 1
# Calls a port carried over from another REL (no prototype, or a shared file calling a game
# function the original never calls) build fine but run the wrong code.
python3 tools/callcheck.py || { echo "CALLCHECK FAILED"; exit 1; }
