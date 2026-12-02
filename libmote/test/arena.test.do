source "$(dirname "$0")/../../bin/load-profile"
redo-ifchange arena.c ../arena.o ../allocator.o
"$CC" -I../include $CFLAGS -o "$3" arena.c ../arena.o ../allocator.o
