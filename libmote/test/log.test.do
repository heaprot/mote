source "$(dirname "$0")/../../bin/load-profile"
INPUT='log.c ../allocator.o ../arena.o ../iter.o ../list.o ../log.o ../spinlock.o'
redo-ifchange $INPUT
"$CC" -I../include $CFLAGS -o "$3" $INPUT
