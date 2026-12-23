#!/bin/sh
# Port a finished engine REL's library to a new engine REL in one step.
#
# usage: tools/portlib.sh <NewRel> [RefRel]
#   NewRel needs its splits.txt with a lib.c section and a configure.py entry first
#   (see "Engine REL lessons" in docs/minigame_playbook.md); RefRel defaults to the
#   reference tools/libplan.py ranks first.
#
# Steps: libplan (pick the reference), libmatch (map), libport (write
# src/REL/<NewRel>/lib.c.port, never over an existing lib.c), then a list of the
# reference functions with no twin, to drop or graft. Run tools/callcheck.py on the
# REL once lib.c builds: a port keeps the reference's names for its game-side callees.
cd "$(dirname "$0")/.." || exit 1
new=$1
[ -n "$new" ] || { sed -n 3,13p "$0"; exit 1; }
ref=$2
if [ -z "$ref" ]; then
    ref=$(python3 tools/libplan.py "$new" | awk 'NR==2 {print $1}')
fi
[ -n "$ref" ] || { echo "no reference found; build $new first"; exit 1; }
echo "reference: $ref"
map=/tmp/portlib_${new}_from_${ref}.json
python3 tools/libmatch.py "$ref" lib "$new" lib --map "$map" | grep -v '^equal' || exit 1
out=src/REL/$new/lib.c.port
python3 tools/libport.py "src/REL/$ref/lib.c" "$map" "$out" | tail -1
refpre=$(echo "$ref" | sed 's/[dD][lL][lL]$//' | tr a-z A-Z)
newpre=$(echo "$new" | sed 's/[dD][lL][lL]$//' | tr a-z A-Z)
sed -i "s/$ref/$new/g; s/${refpre}_/${newpre}_/g" "$out"
echo "wrote $out (rename to lib.c once the 'not in map' functions above are dropped or grafted)"
