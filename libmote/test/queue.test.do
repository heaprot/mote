source "$(dirname "$0")/../../bin/load-profile"
INPUT='queue.c ../queue.o'
redo-ifchange $INPUT
"$CC" -I../include $CFLAGS -o "$3" $INPUT
