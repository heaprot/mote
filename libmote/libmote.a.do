source "$(dirname "$0")/../bin/load-profile"

O='
arena.o
writer.o
'

redo-ifchange $O

rm -f "$3" 2>/dev/null
"$AR" rcs "$3" $O
